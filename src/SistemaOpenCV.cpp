#include "SistemaOpenCV.h"

//--------------------------------------------------------------
void SistemaOpenCV::setup(
    int larguraCamera,
    int alturaCamera,
    int larguraTela,
    int alturaTela
) {

    larguraCam = larguraCamera;
    alturaCam = alturaCamera;
    larguraJanela = larguraTela;
    alturaJanela = alturaTela;

    colorImg.allocate(
        larguraCam,
        alturaCam
    );

    grayImg.allocate(
        larguraCam,
        alturaCam
    );

    std::string caminhoCascade = localizarCascade();

    cascadeCarregado = !caminhoCascade.empty();

    if (cascadeCarregado) {

        haarFinder.setup(
            caminhoCascade
        );

        haarFinder.setNeighbors(5);
        haarFinder.setScaleHaar(1.15f);

        ofLogNotice("SistemaOpenCV")
            << "Cascade carregado: " << caminhoCascade;

    } else {

        ofLogError("SistemaOpenCV")
            << "Nao foi possivel encontrar haarcascade_frontalface_default.xml. "
            << "Use bin/data/haarcascades/haarcascade_frontalface_default.xml";
    }
}

//--------------------------------------------------------------
void SistemaOpenCV::update(
    const ofPixels& pixelsCamera,
    bool frameNovo
) {

    if (!ativo) {
        rostosDetectados.clear();
        rostosSuavizados.clear();
        return;
    }

    if (!cascadeCarregado) {
        rostosDetectados.clear();
        rostosSuavizados.clear();
        return;
    }

    if (!frameNovo) {
        return;
    }

    if (!pixelsCamera.isAllocated()) {
        return;
    }

    if (
        pixelsCamera.getWidth() != larguraCam ||
        pixelsCamera.getHeight() != alturaCam
    ) {
        ofLogWarning("SistemaOpenCV")
            << "Pixels da camera com tamanho inesperado: "
            << pixelsCamera.getWidth() << "x" << pixelsCamera.getHeight()
            << " esperado: " << larguraCam << "x" << alturaCam;
        return;
    }

    colorImg.setFromPixels(
        pixelsCamera
    );

    grayImg = colorImg;

    haarFinder.findHaarObjects(
        grayImg,
        minFaceWidth,
        minFaceHeight
    );

    std::vector<RostoPresenca> deteccoes;
    deteccoes.reserve(
        haarFinder.blobs.size()
    );

    for (std::size_t i = 0; i < haarFinder.blobs.size(); i++) {

        auto& blob = haarFinder.blobs[i];

        glm::vec2 centroCamera(
            blob.boundingRect.getCenter().x,
            blob.boundingRect.getCenter().y
        );

        glm::vec2 centroTela = converterCameraParaTela(
            centroCamera
        );

        float escalaX = larguraJanela / (float)larguraCam;
        float escalaY = alturaJanela / (float)alturaCam;
        float escalaMedia = (escalaX + escalaY) * 0.5f;

        float raio =
            std::max(
                blob.boundingRect.width,
                blob.boundingRect.height
            ) * 0.5f * escalaMedia;

        // Filtro extra contra falsos positivos pequenos ou excessivamente estreitos.
        if (raio < 42.0f) {
            continue;
        }

        RostoPresenca rosto;
        rosto.setup(
            proximoId + (int)i,
            centroTela,
            raio
        );

        deteccoes.push_back(
            rosto
        );
    }

    std::sort(
        deteccoes.begin(),
        deteccoes.end(),
        [](const RostoPresenca& a, const RostoPresenca& b) {
            return a.raio > b.raio;
        }
    );

    if ((int)deteccoes.size() > maxRostosOpenCV) {
        deteccoes.resize(
            maxRostosOpenCV
        );
    }

    atualizarTracking(
        deteccoes
    );
}

//--------------------------------------------------------------
void SistemaOpenCV::atualizarTracking(
    const std::vector<RostoPresenca>& deteccoes
) {

    std::vector<RostoPresenca> novosSuavizados;
    std::vector<bool> usado(
        rostosSuavizados.size(),
        false
    );

    for (const auto& deteccao : deteccoes) {

        int melhorIndice = -1;
        float melhorDistancia = distanciaMaximaTracking;

        for (int i = 0; i < (int)rostosSuavizados.size(); i++) {

            if (usado[i]) {
                continue;
            }

            float d = glm::distance(
                deteccao.posicao,
                rostosSuavizados[i].posicao
            );

            if (d < melhorDistancia) {
                melhorDistancia = d;
                melhorIndice = i;
            }
        }

        RostoPresenca suavizado;

        if (melhorIndice >= 0) {

            usado[melhorIndice] = true;

            const auto& anterior = rostosSuavizados[melhorIndice];

            glm::vec2 novaPos = glm::mix(
                anterior.posicao,
                deteccao.posicao,
                suavizacaoPosicao
            );

            float novoRaio = ofLerp(
                anterior.raio,
                deteccao.raio,
                suavizacaoRaio
            );

            suavizado.setup(
                anterior.id,
                novaPos,
                novoRaio
            );

            suavizado.velocidade = novaPos - anterior.posicao;

        } else {

            suavizado.setup(
                proximoId++,
                deteccao.posicao,
                deteccao.raio
            );
        }

        novosSuavizados.push_back(
            suavizado
        );
    }

    rostosSuavizados = novosSuavizados;
    rostosDetectados = rostosSuavizados;
}

//--------------------------------------------------------------
void SistemaOpenCV::drawDebug() const {

    ofPushStyle();
    ofNoFill();

    if (ativo) {

        for (const auto& rosto : rostosDetectados) {

            ofSetColor(
                255,
                80,
                80,
                230
            );
            ofSetLineWidth(2.0f);

            ofDrawCircle(
                rosto.posicao,
                rosto.raio
            );

        }
    }

    ofPopStyle();
}

//--------------------------------------------------------------
void SistemaOpenCV::windowResized(
    int w,
    int h
) {

    larguraJanela = w;
    alturaJanela = h;
}

//--------------------------------------------------------------
const std::vector<RostoPresenca>& SistemaOpenCV::getRostos() const {

    return rostosDetectados;
}

//--------------------------------------------------------------
bool SistemaOpenCV::getAtivo() const {

    return ativo;
}

//--------------------------------------------------------------
void SistemaOpenCV::keyPressed(
    int key
) {

    if (key == 'o' || key == 'O') {
        ativo = !ativo;
        if (!ativo) {
            rostosDetectados.clear();
            rostosSuavizados.clear();
        }
    }
}

//--------------------------------------------------------------
glm::vec2 SistemaOpenCV::converterCameraParaTela(
    const glm::vec2& pontoCamera
) const {

    // A camada visual da câmera/flow é espelhada horizontalmente.
    // O OpenCV analisa pixels crus; esta conversão coloca o círculo vermelho sobre a posição visual correta.
    float xEspelhado = larguraCam - pontoCamera.x;

    return glm::vec2(
        ofMap(
            xEspelhado,
            0,
            larguraCam,
            0,
            larguraJanela,
            true
        ),
        ofMap(
            pontoCamera.y,
            0,
            alturaCam,
            0,
            alturaJanela,
            true
        )
    );
}

//--------------------------------------------------------------
std::string SistemaOpenCV::localizarCascade() const {

    std::vector<std::string> caminhos = {
        "haarcascades/haarcascade_frontalface_default.xml",
        "haarcascade_frontalface_default.xml"
    };

    for (const auto& caminho : caminhos) {
        if (ofFile::doesFileExist(caminho)) {
            return caminho;
        }
    }

    return "";
}
