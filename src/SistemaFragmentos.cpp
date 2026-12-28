#include "SistemaFragmentos.h"

//--------------------------------------------------------------
void SistemaFragmentos::setup(
    int larguraJanela,
    int alturaJanela
) {

    windowWidth = larguraJanela;
    windowHeight = alturaJanela;

    colunas = 4;
    linhas = 3;
    quantidade = colunas * linhas;

    fragmentoW = 165.0f;
    fragmentoH = 260.0f;

    forcaFormacaoAtual = 0.0f;
    forcaFormacaoAlvo = 0.0f;

    modoDebug = false;

    criarFragmentos();
}

//--------------------------------------------------------------
void SistemaFragmentos::update() {

    float dt = 1.0f / max(ofGetFrameRate(), 1.0f);

    glm::vec2 tamanhoJanela(
        windowWidth,
        windowHeight
    );

    atualizarAlvosGrid();

    forcaFormacaoAtual = ofLerp(
        forcaFormacaoAtual,
        forcaFormacaoAlvo,
        0.14f
    );

    for (auto& fragmento : fragmentos) {

        if(travado){fragmento.encaixar();continue;}
        fragmento.update(
            dt,
            tamanhoJanela,
            forcaFormacaoAtual
        );
    }
}

//--------------------------------------------------------------
void SistemaFragmentos::draw(
    const SistemaFotos* sistemaFotos
) const {

    if (modoDebug) {
        drawDebugGrid();
    }

    for (const auto& fragmento : fragmentos) {
        fragmento.draw(
            modoDebug,
            sistemaFotos
        );
    }


}

//--------------------------------------------------------------
//--------------------------------------------------------------
void SistemaFragmentos::setForcaFormacaoExterna(
    float valor
) {

    forcaFormacaoAlvo = ofClamp(
        valor,
        0.0f,
        1.0f
    );
}
//--------------------------------------------------------------
void SistemaFragmentos::keyPressed(
    int key
) {

    if(key=='+' || key=='=' || key=='-' || key=='_'){
        ocupacao=ofClamp(ocupacao+((key=='-'||key=='_')?-.05f:.05f),.40f,1.f);
        atualizarAlvosGrid();
        return;
    }
    if (key == 'm' || key == 'M') {
        modoDebug = !modoDebug;
    }

    // Estado 1: livre
    if (key == 'l' || key == 'L') {
        forcaFormacaoAlvo = 0.0f;

        glm::vec2 tamanhoJanela(
            windowWidth,
            windowHeight
        );

        for (auto& fragmento : fragmentos) {
            fragmento.reativarLivre(
                tamanhoJanela
            );
        }
    }

    // Estado 2: aproximação viva
    if (key == 'g' || key == 'G') {
        forcaFormacaoAlvo = 0.24f;
    }

    // Estado 3: formação forte
    if (key == 'h' || key == 'H') {
        forcaFormacaoAlvo = 0.88f;
    }

    if (key == '3') {
        setModoGrid(
            3
        );
    }

    if (key == '4') {
        setModoGrid(
            4
        );
    }
}

//--------------------------------------------------------------
void SistemaFragmentos::reset() {
    travado = false;
    forcaFormacaoAtual = 0;
    forcaFormacaoAlvo = 0;
    criarFragmentos();
}

//--------------------------------------------------------------
void SistemaFragmentos::windowResized(
    int w,
    int h
) {

    windowWidth = w;
    windowHeight = h;

    atualizarAlvosGrid();
}

//--------------------------------------------------------------
int SistemaFragmentos::getColunas() const {

    return colunas;
}

//--------------------------------------------------------------
int SistemaFragmentos::getLinhas() const {

    return linhas;
}

//--------------------------------------------------------------
int SistemaFragmentos::getQuantidade() const {

    return quantidade;
}

//--------------------------------------------------------------
void SistemaFragmentos::criarFragmentos() {

    fragmentos.clear();

    quantidade = colunas * linhas;

    fragmentos.reserve(
        quantidade
    );

    glm::vec2 tamanhoJanela(
        windowWidth,
        windowHeight
    );

    for (int i = 0; i < quantidade; i++) {

        int colInicial = i % colunas;
        int linInicial = i / colunas;

        float celulaW = windowWidth / (float)colunas;
        float celulaH = windowHeight / (float)linhas;

        glm::vec2 posicaoInicial(
            celulaW * colInicial + celulaW * 0.5f + ofRandom(-90.0f, 90.0f),
            celulaH * linInicial + celulaH * 0.5f + ofRandom(-70.0f, 70.0f)
        );

        Fragmento fragmento;

        fragmento.setup(
            criarId(i),
            posicaoInicial,
            glm::vec2(fragmentoW, fragmentoH),
            tamanhoJanela
        );

        fragmentos.push_back(
            fragmento
        );
    }

    atualizarAlvosGrid();
}

//--------------------------------------------------------------
void SistemaFragmentos::atualizarAlvosGrid() {
    // As bordas de 12 px de Fragmento precisam caber mesmo em 1024 x 768.
    float livreX=std::min(windowWidth-26.f,windowWidth*ocupacao);
    float livreY=std::min(windowHeight-26.f,windowHeight*ocupacao);
    float escala=std::max(.01f,std::min(livreX/(165.f*colunas),livreY/(260.f*linhas)));
    fragmentoW=165.f*escala; fragmentoH=260.f*escala;

    float areaW = colunas * fragmentoW;
    float areaH = linhas * fragmentoH;

    float offsetX = (windowWidth - areaW) * 0.5f;
    float offsetY = (windowHeight - areaH) * 0.5f;

    for (int i = 0; i < (int)fragmentos.size(); i++) {

        int col = i % colunas;
        int lin = i / colunas;

        glm::vec2 alvo(
            offsetX + col * fragmentoW + fragmentoW * 0.5f,
            offsetY + lin * fragmentoH + fragmentoH * 0.5f
        );

        glm::vec2 antigo=fragmentos[i].getAlvoGrid();
        if(glm::distance(antigo,alvo)>.01f && glm::distance(fragmentos[i].getPosicao(),antigo)<25.f && forcaFormacaoAtual>=.80f){
            fragmentos[i].setAlvoGrid(alvo);
            fragmentos[i].encaixar();
        }
        fragmentos[i].redimensionar(glm::vec2(fragmentoW,fragmentoH));
        fragmentos[i].setAlvoGrid(
            alvo
        );
    }
}

//--------------------------------------------------------------
void SistemaFragmentos::setModoGrid(
    int novasLinhas
) {

    if (novasLinhas != 3 && novasLinhas != 4) {
        return;
    }

    linhas = novasLinhas;
    quantidade = colunas * linhas;

    criarFragmentos();
}

//--------------------------------------------------------------
void SistemaFragmentos::drawDebugGrid() const {

    float areaW = colunas * fragmentoW;
    float areaH = linhas * fragmentoH;

    float offsetX = (windowWidth - areaW) * 0.5f;
    float offsetY = (windowHeight - areaH) * 0.5f;

    ofPushStyle();

    ofNoFill();
    ofSetLineWidth(1.0f);
    ofSetColor(
        255,
        255,
        255,
        80
    );

    ofDrawRectangle(
        offsetX,
        offsetY,
        areaW,
        areaH
    );

    for (const auto& fragmento : fragmentos) {

        glm::vec2 alvo = fragmento.getAlvoGrid();

        ofSetColor(
            80,
            180,
            255,
            160
        );

        ofFill();
        ofDrawCircle(
            alvo.x,
            alvo.y,
            4.0f
        );

        ofSetColor(
            80,
            180,
            255,
            80
        );

        ofDrawLine(
            fragmento.getPosicao(),
            alvo
        );

        ofSetColor(
            255,
            255,
            255,
            180
        );

    }

    ofPopStyle();
}

//--------------------------------------------------------------
//--------------------------------------------------------------
void SistemaFragmentos::drawLegenda() const {

    ofPushStyle();

    ofSetColor(
        255,
        255,
        255,
        220
    );

    float x = 20.0f;
    float y = 135.0f;
    float espaco = 17.0f;

    std::vector<std::string> linhasTexto;

    linhasTexto.push_back("[FRAGMENTOS]");
    linhasTexto.push_back("M = debug ON/OFF");
    linhasTexto.push_back("L = livre");
    linhasTexto.push_back("G = aproximacao viva");
    linhasTexto.push_back("H = formacao final");
    linhasTexto.push_back("R = reset fragmentos");
    linhasTexto.push_back("3 = grid 4x3 / 12 fragmentos");
    linhasTexto.push_back("4 = grid 4x4 / 16 fragmentos");
    linhasTexto.push_back("I = recarregar fotos");
    linhasTexto.push_back("T = rostos fake futuro");
    linhasTexto.push_back("");
    linhasTexto.push_back("Grid atual: 4x" + ofToString(linhas));
    linhasTexto.push_back("Fragmentos: " + ofToString(quantidade));
    linhasTexto.push_back("Forca grid: " + ofToString(forcaFormacaoAtual, 2));

    for (const auto& linha : linhasTexto) {

        ofDrawBitmapString(
            linha,
            x,
            y
        );

        y += espaco;
    }

    ofPopStyle();
}

//--------------------------------------------------------------
std::string SistemaFragmentos::criarId(
    int indice
) const {

    int col = indice % colunas;
    int lin = indice / colunas;

    char letra = static_cast<char>('A' + lin);

    return std::string(1, letra) + ofToString(col + 1);
}

float SistemaFragmentos::erroMaximo() const {
    if(fragmentos.empty()) return 1e6f;
    float erro=0;
    for(const auto& p:fragmentos)
        erro=std::max(erro,glm::distance(p.getPosicao(),p.getAlvoGrid()));
    return erro;
}
