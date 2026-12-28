#include "SistemaEstadoColetivo.h"

//--------------------------------------------------------------
void SistemaEstadoColetivo::setup() {

    coesaoGrupo = 0.0f;
    estabilidadeGrupo = 0.0f;
    forcaFormacao = 0.0f;
    rostosAtivos = 0;
}

//--------------------------------------------------------------
void SistemaEstadoColetivo::update(
    const std::vector<RostoPresenca>& rostos
) {

    rostosAtivos = std::min(
        (int)rostos.size(),
        maxRostosConsiderados
    );

    if (rostosAtivos < minRostosParaAtivar) {

        coesaoGrupo = ofLerp(coesaoGrupo, 0.0f, 0.12f);
        estabilidadeGrupo = ofLerp(estabilidadeGrupo, 0.0f, 0.10f);
        forcaFormacao = ofLerp(forcaFormacao, 0.0f, 0.14f);
        return;
    }

    float novaCoesao = calcularCoesao(
        rostos,
        rostosAtivos
    );

    float novaEstabilidade = calcularEstabilidade(
        rostos,
        rostosAtivos
    );

    coesaoGrupo = ofLerp(
        coesaoGrupo,
        novaCoesao,
        0.12f
    );

    estabilidadeGrupo = ofLerp(
        estabilidadeGrupo,
        novaEstabilidade,
        0.12f
    );

    float forcaAlvo =
        pow(coesaoGrupo, 1.05f) *
        pow(estabilidadeGrupo, 1.10f);

    forcaFormacao = ofLerp(
        forcaFormacao,
        forcaAlvo,
        0.16f
    );
}

//--------------------------------------------------------------
float SistemaEstadoColetivo::getForcaFormacao() const {

    return forcaFormacao;
}

//--------------------------------------------------------------
float SistemaEstadoColetivo::calcularCoesao(
    const std::vector<RostoPresenca>& rostos,
    int quantidade
) const {

    if (quantidade < 2) {
        return 0.0f;
    }

    // Mede o coletivo como campo espacial: usa a distância média entre bordas.
    // Assim 2 rostos já podem formar G/H, e um rosto distante ainda influencia o grupo.
    float somaDistancias = 0.0f;
    int pares = 0;

    for (int i = 0; i < quantidade; i++) {
        for (int j = i + 1; j < quantidade; j++) {

            float d = rostos[i].distanciaBordas(
                rostos[j]
            );

            d = std::max(
                d,
                0.0f
            );

            somaDistancias += d;
            pares++;
        }
    }

    if (pares == 0) {
        return 0.0f;
    }

    float distanciaMedia = somaDistancias / (float)pares;

    float coesao = ofMap(
        distanciaMedia,
        distanciaGrupoCoeso,
        distanciaGrupoDisperso,
        1.0f,
        0.0f,
        true
    );

    return coesao;
}

//--------------------------------------------------------------
float SistemaEstadoColetivo::calcularEstabilidade(
    const std::vector<RostoPresenca>& rostos,
    int quantidade
) const {

    float movimentoMedio = 0.0f;

    for (int i = 0; i < quantidade; i++) {
        movimentoMedio += glm::length(
            rostos[i].velocidade
        );
    }

    movimentoMedio /= std::max(
        quantidade,
        1
    );

    float estabilidade = ofMap(
        movimentoMedio,
        movimentoTolerado,
        movimentoExcessivo,
        1.0f,
        0.0f,
        true
    );

    return estabilidade;
}

//--------------------------------------------------------------
void SistemaEstadoColetivo::drawDebug(
    float x,
    float y
) const {

    ofPushStyle();

    ofSetColor(
        120,
        200,
        255,
        230
    );

    float espaco = 17.0f;

    ofDrawBitmapString("[ESTADO COLETIVO]", x, y);
    y += espaco;
    ofDrawBitmapString("Rostos considerados: " + ofToString(rostosAtivos), x, y);
    y += espaco;
    ofDrawBitmapString("Minimo para ativar: " + ofToString(minRostosParaAtivar), x, y);
    y += espaco;
    ofDrawBitmapString("Coesao grupo: " + ofToString(coesaoGrupo, 2), x, y);
    y += espaco;
    ofDrawBitmapString("Estabilidade: " + ofToString(estabilidadeGrupo, 2), x, y);
    y += espaco;
    ofDrawBitmapString("Forca formacao: " + ofToString(forcaFormacao, 2), x, y);
    y += espaco;

    std::string estadoTexto = "L";

    if (forcaFormacao > 0.22f) {
        estadoTexto = "G";
    }

    if (forcaFormacao > 0.72f) {
        estadoTexto = "H";
    }

    ofDrawBitmapString(
        "Estado sugerido: " + estadoTexto,
        x,
        y
    );

    ofPopStyle();
}
