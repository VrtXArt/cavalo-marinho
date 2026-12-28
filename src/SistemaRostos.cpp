#include "SistemaRostos.h"

//--------------------------------------------------------------
void SistemaRostos::setup(
    int largura,
    int altura
) {

    larguraJanela = largura;
    alturaJanela = altura;
}

//--------------------------------------------------------------
void SistemaRostos::update() {

    float dt = 1.0f / std::max(
        ofGetFrameRate(),
        1.0f
    );

    for (auto& rosto : rostosFake) {
        rosto.update(dt);
    }

    atualizarRostosCombinados();
}

//--------------------------------------------------------------
void SistemaRostos::atualizarRostosCombinados() {

    rostosCombinados.clear();

    if (fakeAtivo) {

        for (const auto& rosto : rostosFake) {
            rostosCombinados.push_back(rosto);
        }
    }

    for (const auto& rosto : rostosOpenCV) {
        rostosCombinados.push_back(rosto);
    }
}

//--------------------------------------------------------------
void SistemaRostos::draw() const {

    if (fakeAtivo) {

        for (const auto& rosto : rostosFake) {

            rosto.draw(false);
        }
    }


}

//--------------------------------------------------------------
void SistemaRostos::adicionarRostosExternos(
    const std::vector<RostoPresenca>& externos
) {

    rostosOpenCV = externos;

    atualizarRostosCombinados();
}

//--------------------------------------------------------------
void SistemaRostos::keyPressed(
    int key
) {

    if (key == 'r' || key == 'R') {
        rostosFake.clear();
        rostoSelecionado = -1;
        proximoId = 0;
        atualizarRostosCombinados();
    }
    if (key == 't' || key == 'T') {
        fakeAtivo = !fakeAtivo;
    }
}

//--------------------------------------------------------------
void SistemaRostos::mousePressed(
    int x,
    int y,
    int button
) {

    if (!fakeAtivo) {
        return;
    }

    glm::vec2 mouse(x, y);

    rostoSelecionado = -1;

    for (auto& rosto : rostosFake) {
        rosto.selecionado = false;
    }

    for (int i = 0; i < (int)rostosFake.size(); i++) {

        if (rostosFake[i].contemPonto(mouse)) {

            rostoSelecionado = i;

            rostosFake[i].selecionado = true;

            return;
        }
    }

    if ((int)rostosFake.size() >= maxRostos) {
        return;
    }

    RostoPresenca rosto;

    rosto.setup(
        proximoId,
        mouse,
        ofRandom(55.0f, 90.0f)
    );

    rostosFake.push_back(rosto);

    proximoId++;
}

//--------------------------------------------------------------
void SistemaRostos::mouseDragged(
    int x,
    int y,
    int button
) {

    if (!fakeAtivo) {
        return;
    }

    if (
        rostoSelecionado < 0 ||
        rostoSelecionado >= (int)rostosFake.size()
    ) {
        return;
    }

    glm::vec2 novaPos(x, y);

    auto& rosto = rostosFake[rostoSelecionado];

    rosto.velocidade =
        (novaPos - rosto.posicao) * 0.25f;

    rosto.posicao = novaPos;
}

//--------------------------------------------------------------
void SistemaRostos::mouseReleased(
    int x,
    int y,
    int button
) {

    if (
        rostoSelecionado >= 0 &&
        rostoSelecionado < (int)rostosFake.size()
    ) {

        rostosFake[rostoSelecionado].selecionado = false;
    }

    rostoSelecionado = -1;
}

//--------------------------------------------------------------
void SistemaRostos::drawLegenda() const {

    ofPushStyle();

    ofSetColor(
        120,
        255,
        120,
        220
    );

    float x = 20;
    float y = 410;

    ofDrawBitmapString("[ROSTOS]", x, y);

    y += 18;

    ofDrawBitmapString(
        "T = fake ON/OFF",
        x,
        y
    );

    y += 18;

    ofDrawBitmapString(
        "Rostos fake: " +
        ofToString(rostosFake.size()),
        x,
        y
    );

    y += 18;

    ofDrawBitmapString(
        "Rostos OpenCV: " +
        ofToString(rostosOpenCV.size()),
        x,
        y
    );

    y += 18;

    ofDrawBitmapString(
        "Total coletivo: " +
        ofToString(rostosCombinados.size()),
        x,
        y
    );

    y += 18;

    ofDrawBitmapString(
        "Maximo: " +
        ofToString(maxRostos),
        x,
        y
    );

    ofPopStyle();
}

//--------------------------------------------------------------
const std::vector<RostoPresenca>&
SistemaRostos::getRostos() const {

    return rostosCombinados;
}

//--------------------------------------------------------------
bool SistemaRostos::getFakeAtivo() const {

    return fakeAtivo;
}
