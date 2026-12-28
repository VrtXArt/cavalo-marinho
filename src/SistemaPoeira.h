#pragma once

#include "ofMain.h"
#include "Interacao.h"
#include "ofxFlowTools.h"

using namespace flowTools;

class SistemaPoeira {

public:

    void setup(int larguraJanela, int alturaJanela);
    void updateCamera();
    void updateFlow(const std::vector<cavalo::Traco>& tracos);
    void drawRastro();
    void draw();

    void keyPressed(int key);
    void windowResized(int w, int h);

    void reset();
    bool getMouseLivre() const { return mouseLivre; }

    const ofPixels& getCameraPixels() const;
    bool isCameraFrameNew() const;
    int getCameraWidth() const;
    int getCameraHeight() const;

private:

    int densityWidth = 640;
    int densityHeight = 360;

    int simulationWidth = 320;
    int simulationHeight = 180;

    int windowWidth = 0;
    int windowHeight = 0;

    ofVideoGrabber camera;
    ofFbo cameraFbo;

    struct Marca {float x,y,t,intensidade;};
    std::vector<Marca> marcas;
    ofFbo tinta;
    bool mouseLivre = false;
    bool cameraFrameNovo = false;

    ftOpticalFlow opticalFlow;
    ftVelocityBridgeFlow velocityBridgeFlow;
    ftDensityBridgeFlow densityBridgeFlow;
    ftTemperatureBridgeFlow temperatureBridgeFlow;
    ftFluidFlow fluidFlow;
    ftParticleFlow particleFlow;

    ftMouseFlow densityMouseFlow;
    ftMouseFlow velocityMouseFlow;

    vector<ftFlow*> flows;
    vector<ftMouseFlow*> mouseFlows;

    bool mostrarCamera = false;
    bool mostrarParticulas = false;
    bool mostrarMouseFlow = false;
    bool telaCheia = false;

    // Ajustes visuais principais da poeira.
    // A câmera crua continua preservada para o OpenCV; estes valores afetam só a camada visual/flow.
    float alphaEntradaFlow = 85.0f;
    float alphaFluidDraw = 105.0f;
    float alphaParticleDraw = 55.0f;
};
