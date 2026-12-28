#pragma once

#include "ofMain.h"
#include "RostoPresenca.h"

class SistemaEstadoColetivo {

public:

    void setup();

    void update(
        const std::vector<RostoPresenca>& rostos
    );

    void drawDebug(
        float x,
        float y
    ) const;

    float getForcaFormacao() const;
    int getRostosAtivos() const { return rostosAtivos; }
    int getMinRostos() const { return minRostosParaAtivar; }
    float getCoesao() const { return coesaoGrupo; }
    float getEstabilidade() const { return estabilidadeGrupo; }

private:

    int minRostosParaAtivar = 2;
    int maxRostosConsiderados = 10;

    // Calibragem coletiva: campo humano, não rostos colados.
    float distanciaGrupoCoeso = 430.0f;
    float distanciaGrupoDisperso = 760.0f;

    // Tolerância para movimentos humanos reais.
    float movimentoTolerado = 3.0f;
    float movimentoExcessivo = 28.0f;

    float coesaoGrupo = 0.0f;
    float estabilidadeGrupo = 0.0f;
    float forcaFormacao = 0.0f;

    int rostosAtivos = 0;

    float calcularCoesao(
        const std::vector<RostoPresenca>& rostos,
        int quantidade
    ) const;

    float calcularEstabilidade(
        const std::vector<RostoPresenca>& rostos,
        int quantidade
    ) const;
};
