#pragma once

#include "ofMain.h"
#include "SistemaFotos.h"

class Fragmento {

public:

    void setup(
        const std::string& novoId,
        const glm::vec2& posicaoInicial,
        const glm::vec2& tamanhoVisual,
        const glm::vec2& tamanhoJanela
    );

    void redimensionar(glm::vec2 t){ tamanho=t; }
    void encaixar(){posicao=alvoGrid; velocidade=glm::vec2(0); rotacao=0;}
    void update(
        float dt,
        const glm::vec2& tamanhoJanela,
        float forcaFormacao
    );

    void draw(
        bool modoDebug,
        const SistemaFotos* sistemaFotos
    ) const;

    void reativarLivre(
        const glm::vec2& tamanhoJanela
    );

    void setAlvoGrid(
        const glm::vec2& novoAlvo
    );

    const std::string& getId() const;
    glm::vec2 getPosicao() const;
    glm::vec2 getVelocidade() const;
    glm::vec2 getTamanho() const;
    glm::vec2 getAlvoGrid() const;

private:

    std::string id;

    glm::vec2 posicao;
    glm::vec2 velocidade;
    glm::vec2 aceleracao;

    glm::vec2 alvoLivre;
    glm::vec2 alvoGrid;
    glm::vec2 tamanho;

    float seed;
    float rotacao;
    float velocidadeRotacao;
    float alpha;

    void escolherNovoAlvoLivre(
        const glm::vec2& tamanhoJanela
    );

    void limitarDentroDaTela(
        const glm::vec2& tamanhoJanela
    );
};
