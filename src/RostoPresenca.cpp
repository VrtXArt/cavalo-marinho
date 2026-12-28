#include "RostoPresenca.h"

//--------------------------------------------------------------
void RostoPresenca::setup(
    int novoId,
    const glm::vec2& posInicial,
    float novoRaio
) {

    id = novoId;

    posicao = posInicial;

    velocidade = glm::vec2(0.0f);

    raio = novoRaio;

    selecionado = false;
}

//--------------------------------------------------------------
void RostoPresenca::update(
    float dt
) {

    posicao += velocidade * dt * 60.0f;

    velocidade *= 0.92f;
}

//--------------------------------------------------------------
void RostoPresenca::draw(
    bool debug
) const {

    ofPushStyle();

    ofNoFill();

    ofSetLineWidth(2.0f);

    if (selecionado) {

        ofSetColor(
            255,
            180,
            80
        );

    } else {

        ofSetColor(
            80,
            255,
            120
        );
    }

    ofDrawCircle(
        posicao,
        raio
    );

    ofDrawLine(
        posicao.x - raio,
        posicao.y,
        posicao.x + raio,
        posicao.y
    );

    ofDrawLine(
        posicao.x,
        posicao.y - raio,
        posicao.x,
        posicao.y + raio
    );

    if (debug) {

        ofDrawBitmapString(
            "ID " + ofToString(id),
            posicao.x - 12,
            posicao.y - raio - 8
        );
    }

    ofPopStyle();
}

//--------------------------------------------------------------
float RostoPresenca::distanciaBordas(
    const RostoPresenca& outro
) const {

    float distanciaCentros =
        glm::distance(
            posicao,
            outro.posicao
        );

    return distanciaCentros - raio - outro.raio;
}

//--------------------------------------------------------------
bool RostoPresenca::contemPonto(
    const glm::vec2& ponto
) const {

    return glm::distance(
        posicao,
        ponto
    ) <= raio;
}
