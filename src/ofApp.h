#pragma once

#include "ofMain.h"
#include "ofxGui.h"
#include <array>
#include "SistemaSom.h"
#include "SistemaPoeira.h"
#include "SistemaFragmentos.h"
#include "SistemaFotos.h"
#include "SistemaRostos.h"
#include "SistemaEstadoColetivo.h"
#include "SistemaOpenCV.h"

class ofApp : public ofBaseApp {

public:

    void setup();
    void exit() override;
    void audioOut(ofSoundBuffer& buffer) override;
    void update();
    void draw();

    void keyPressed(int key);

    void windowResized(int w, int h);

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

private:

    ofxPanel gui;
    std::array<ofParameter<std::string>, 22> hud;
    void atualizarGui();
    bool cliqueGui = false;
    SistemaPoeira sistemaPoeira;
    SistemaFragmentos sistemaFragmentos;
    SistemaFotos sistemaFotos;
    SistemaRostos sistemaRostos;
    SistemaEstadoColetivo sistemaEstadoColetivo;
    SistemaOpenCV sistemaOpenCV;

    cavalo::Gestos gestos;
    cavalo::Evento evento;
    cavalo::SistemaSom som;
    ofSoundStream stream;
    ofShader revelacao;
    bool audioOK=false, shaderOK=false, mudo=false, painel=false;
    bool controleAutomaticoRostos = true;
};
