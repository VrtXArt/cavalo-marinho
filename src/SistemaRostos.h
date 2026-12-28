#pragma once

#include "ofMain.h"
#include "RostoPresenca.h"

class SistemaRostos {

public:

    void setup(
        int largura,
        int altura
    );

    void update();

    void draw() const;

    void keyPressed(
        int key
    );

    void mousePressed(
        int x,
        int y,
        int button
    );

    void mouseDragged(
        int x,
        int y,
        int button
    );

    void mouseReleased(
        int x,
        int y,
        int button
    );

    void adicionarRostosExternos(
        const std::vector<RostoPresenca>& externos
    );

    const std::vector<RostoPresenca>& getRostos() const;

    bool getFakeAtivo() const;
    int getQuantidadeFake() const { return rostosFake.size(); }
    int getMaxRostos() const { return maxRostos; }

private:

    std::vector<RostoPresenca> rostosFake;

    std::vector<RostoPresenca> rostosOpenCV;

    std::vector<RostoPresenca> rostosCombinados;

    int larguraJanela = 0;
    int alturaJanela = 0;

    bool fakeAtivo = true;

    int proximoId = 0;

    int maxRostos = 10;

    int rostoSelecionado = -1;

    void atualizarRostosCombinados();

    void drawLegenda() const;
};
