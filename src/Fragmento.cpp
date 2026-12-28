#include "Fragmento.h"

//--------------------------------------------------------------
void Fragmento::setup(
    const std::string& novoId,
    const glm::vec2& posicaoInicial,
    const glm::vec2& tamanhoVisual,
    const glm::vec2& tamanhoJanela
) {

    id = novoId;
    posicao = posicaoInicial;
    tamanho = tamanhoVisual;

    velocidade = glm::vec2(
        ofRandom(-115.0f, 115.0f),
        ofRandom(-90.0f, 90.0f)
    );

    aceleracao = glm::vec2(0.0f, 0.0f);
    alvoGrid = posicaoInicial;

    seed = ofRandom(1000.0f);
    rotacao = ofRandom(-8.0f, 8.0f);
    velocidadeRotacao = ofRandom(-4.0f, 4.0f);
    alpha = ofRandom(115.0f, 175.0f);

    escolherNovoAlvoLivre(
        tamanhoJanela
    );
}

//--------------------------------------------------------------
void Fragmento::update(
    float dt,
    const glm::vec2& tamanhoJanela,
    float forcaFormacao
) {

    float tempo = ofGetElapsedTimef();

    forcaFormacao = ofClamp(
        forcaFormacao,
        0.0f,
        1.0f
    );

    glm::vec2 direcaoPasseio = alvoLivre - posicao;
    float distanciaPasseio = glm::length(direcaoPasseio);

    if (distanciaPasseio < 180.0f) {
        escolherNovoAlvoLivre(
            tamanhoJanela
        );
    }

    if (distanciaPasseio > 0.001f) {
        direcaoPasseio = glm::normalize(direcaoPasseio);
    }

    float ruidoX = ofNoise(seed, tempo * 0.18f) - 0.5f;
    float ruidoY = ofNoise(seed + 300.0f, tempo * 0.18f) - 0.5f;

    glm::vec2 turbulencia = glm::vec2(
        ruidoX,
        ruidoY
    ) * 95.0f;

    glm::vec2 respiracao = glm::vec2(
        sin(tempo * 0.9f + seed),
        cos(tempo * 0.7f + seed * 0.5f)
    ) * 28.0f;

    glm::vec2 passeio = direcaoPasseio * 75.0f;

    float vidaLivre = ofLerp(
        1.0f,
        0.06f,
        pow(forcaFormacao, 1.8f)
    );

    glm::vec2 forcaOrganica =
        (passeio + turbulencia + respiracao) * vidaLivre;

    glm::vec2 direcaoGrid = alvoGrid - posicao;

    float intensidadeGrid = ofLerp(
        0.0f,
        4.8f,
        pow(forcaFormacao, 1.15f)
    );

    glm::vec2 forcaGrid =
        direcaoGrid * intensidadeGrid;

    aceleracao = forcaOrganica + forcaGrid;

    velocidade += aceleracao * dt;

    float limiteVelocidade = ofLerp(
        180.0f,
        240.0f,
        forcaFormacao
    );

    float velocidadeAtual = glm::length(velocidade);

    if (velocidadeAtual > limiteVelocidade) {
        velocidade = glm::normalize(velocidade) * limiteVelocidade;
    }

    float amortecimento = ofLerp(
        0.995f,
        0.90f,
        pow(forcaFormacao, 1.25f)
    );

    velocidade *= amortecimento;
    posicao += velocidade * dt;

    float vidaRotacao = ofLerp(
        1.0f,
        0.015f,
        pow(forcaFormacao, 1.4f)
    );

    rotacao += velocidadeRotacao * dt * vidaRotacao;
    rotacao += sin(tempo * 0.6f + seed) * 0.015f * vidaRotacao;

    float alinhamentoRotacao = ofLerp(
        0.0f,
        8.5f,
        pow(forcaFormacao, 2.4f)
    );

    rotacao = ofLerp(
        rotacao,
        0.0f,
        alinhamentoRotacao * dt
    );

    limitarDentroDaTela(
        tamanhoJanela
    );
}

//--------------------------------------------------------------
void Fragmento::draw(
    bool modoDebug,
    const SistemaFotos* sistemaFotos
) const {

    ofPushStyle();
    ofPushMatrix();

    ofTranslate(
        posicao.x,
        posicao.y
    );

    ofRotateDeg(
        rotacao
    );

    ofEnableBlendMode(
        OF_BLENDMODE_ALPHA
    );

    const ofImage* foto = nullptr;

    if (sistemaFotos != nullptr) {
        foto = sistemaFotos->getFoto(id);
    }

    if (foto != nullptr && foto->isAllocated()) {

        float escala = std::min(
            tamanho.x / foto->getWidth(),
            tamanho.y / foto->getHeight()
        );

        float drawW = foto->getWidth() * escala;
        float drawH = foto->getHeight() * escala;

        ofSetColor(
            255,
            255,
            255,
            255
        );

        foto->draw(
            -drawW * 0.5f,
            -drawH * 0.5f,
            drawW,
            drawH
        );

        if (modoDebug) {
            ofNoFill();
            ofSetLineWidth(1.2f);
            ofSetColor(255, 255, 255, 130);
            ofDrawRectangle(
                -tamanho.x * 0.5f,
                -tamanho.y * 0.5f,
                tamanho.x,
                tamanho.y
            );
        }

    } else {

        ofSetColor(
            255,
            255,
            255,
            alpha * 0.18f
        );

        ofFill();
        ofDrawRectangle(
            -tamanho.x * 0.5f,
            -tamanho.y * 0.5f,
            tamanho.x,
            tamanho.y
        );

        ofNoFill();
        ofSetLineWidth(1.4f);
        ofSetColor(
            255,
            255,
            255,
            alpha
        );

        ofDrawRectangle(
            -tamanho.x * 0.5f,
            -tamanho.y * 0.5f,
            tamanho.x,
            tamanho.y
        );
    }

    if (modoDebug) {
        ofSetColor(
            255,
            255,
            255,
            230
        );

    }

    ofPopMatrix();
    ofPopStyle();
}

//--------------------------------------------------------------
void Fragmento::reativarLivre(
    const glm::vec2& tamanhoJanela
) {

    escolherNovoAlvoLivre(
        tamanhoJanela
    );

    velocidade += glm::vec2(
        ofRandom(-120.0f, 120.0f),
        ofRandom(-95.0f, 95.0f)
    );
}

//--------------------------------------------------------------
void Fragmento::setAlvoGrid(
    const glm::vec2& novoAlvo
) {

    alvoGrid = novoAlvo;
}

//--------------------------------------------------------------
const std::string& Fragmento::getId() const {

    return id;
}

//--------------------------------------------------------------
glm::vec2 Fragmento::getPosicao() const {

    return posicao;
}

//--------------------------------------------------------------
glm::vec2 Fragmento::getVelocidade() const {

    return velocidade;
}

//--------------------------------------------------------------
glm::vec2 Fragmento::getTamanho() const {

    return tamanho;
}

//--------------------------------------------------------------
glm::vec2 Fragmento::getAlvoGrid() const {

    return alvoGrid;
}

//--------------------------------------------------------------
void Fragmento::escolherNovoAlvoLivre(
    const glm::vec2& tamanhoJanela
) {

    float margemX = tamanho.x * 0.75f;
    float margemY = tamanho.y * 0.75f;

    alvoLivre = glm::vec2(
        ofRandom(margemX, tamanhoJanela.x - margemX),
        ofRandom(margemY, tamanhoJanela.y - margemY)
    );
}

//--------------------------------------------------------------
void Fragmento::limitarDentroDaTela(
    const glm::vec2& tamanhoJanela
) {

    float margemX = tamanho.x * 0.5f + 12.0f;
    float margemY = tamanho.y * 0.5f + 12.0f;

    if (posicao.x < margemX) {
        posicao.x = margemX;
        velocidade.x *= -0.45f;
        escolherNovoAlvoLivre(tamanhoJanela);
    }

    if (posicao.x > tamanhoJanela.x - margemX) {
        posicao.x = tamanhoJanela.x - margemX;
        velocidade.x *= -0.45f;
        escolherNovoAlvoLivre(tamanhoJanela);
    }

    if (posicao.y < margemY) {
        posicao.y = margemY;
        velocidade.y *= -0.45f;
        escolherNovoAlvoLivre(tamanhoJanela);
    }

    if (posicao.y > tamanhoJanela.y - margemY) {
        posicao.y = tamanhoJanela.y - margemY;
        velocidade.y *= -0.45f;
        escolherNovoAlvoLivre(tamanhoJanela);
    }
}
