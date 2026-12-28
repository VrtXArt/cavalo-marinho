#pragma once

#include "ofMain.h"

class RostoPresenca {

public:

    int id;

    glm::vec2 posicao;
    glm::vec2 velocidade;

    float raio;

    bool selecionado;

    void setup(
        int novoId,
        const glm::vec2& posInicial,
        float novoRaio
    );

    void update(
        float dt
    );

    void draw(
        bool debug
    ) const;

    float distanciaBordas(
        const RostoPresenca& outro
    ) const;

    bool contemPonto(
        const glm::vec2& ponto
    ) const;
};
