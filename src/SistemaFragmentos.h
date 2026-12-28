#pragma once

#include "ofMain.h"
#include "Fragmento.h"
#include "SistemaFotos.h"

class SistemaFragmentos {

public:

    void setup(
        int larguraJanela,
        int alturaJanela
    );

    void update();
    float erroMaximo() const;
    float forca() const {return forcaFormacaoAtual;}
    bool travado=false;
    void encaixarAgora(){
        travado=true;
        for(auto& p:fragmentos) p.encaixar();
    }
    void draw(
        const SistemaFotos* sistemaFotos
    ) const;

    void keyPressed(
        int key
    );

    void reset();

    void windowResized(
        int w,
        int h
    );
    void setForcaFormacaoExterna(
        float valor
    );

    int getColunas() const;
    int getLinhas() const;
    int getQuantidade() const;

private:

    std::vector<Fragmento> fragmentos;

    int windowWidth;
    int windowHeight;

    int colunas;
    int linhas;
    int quantidade;

    float ocupacao=0.94f;
    float fragmentoW;
    float fragmentoH;

    float forcaFormacaoAtual;
    float forcaFormacaoAlvo;

    bool modoDebug;

    void criarFragmentos();
    void atualizarAlvosGrid();

    void setModoGrid(
        int novasLinhas
    );

    void drawDebugGrid() const;
    void drawLegenda() const;

    std::string criarId(
        int indice
    ) const;
};
