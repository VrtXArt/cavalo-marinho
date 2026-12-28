#pragma once

#include "ofMain.h"
#include "ofxOpenCv.h"
#include "RostoPresenca.h"

class SistemaOpenCV {

public:

    void setup(
        int larguraCamera,
        int alturaCamera,
        int larguraJanela,
        int alturaJanela
    );

    void update(
        const ofPixels& pixelsCamera,
        bool frameNovo
    );

    void drawDebug() const;

    void windowResized(
        int w,
        int h
    );

    const std::vector<RostoPresenca>& getRostos() const;

    bool getAtivo() const;
    bool getCascadeCarregado() const { return cascadeCarregado; }

    void keyPressed(
        int key
    );

private:

    ofxCvColorImage colorImg;
    ofxCvGrayscaleImage grayImg;
    ofxCvHaarFinder haarFinder;

    bool ativo = true;
    bool cascadeCarregado = false;

    int larguraCam = 0;
    int alturaCam = 0;
    int larguraJanela = 0;
    int alturaJanela = 0;

    int proximoId = 1000;
    int maxRostosOpenCV = 10;

    int minFaceWidth = 72;
    int minFaceHeight = 72;

    float suavizacaoPosicao = 0.35f;
    float suavizacaoRaio = 0.35f;
    float distanciaMaximaTracking = 170.0f;

    std::vector<RostoPresenca> rostosDetectados;
    std::vector<RostoPresenca> rostosSuavizados;

    glm::vec2 converterCameraParaTela(
        const glm::vec2& pontoCamera
    ) const;

    void atualizarTracking(
        const std::vector<RostoPresenca>& deteccoes
    );

    std::string localizarCascade() const;
};
