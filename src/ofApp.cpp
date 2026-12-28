#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {

    ofSetFrameRate(60);
    ofSetVerticalSync(true);
    ofBackground(0);
    gui.setup("Cavalo marinho R09", "cavalo_gui.xml", 12, 12);
    gui.setWidthElements(350);
    const char* nomes[] = {"FPS", "Audio", "Controle", "Evento", "Sopro / rastros", "Erro px", "Grid / fragmentos", "Forca grid", "Fake / quantidade", "CV / cascade", "Rostos reais / total", "Considerados / minimo", "Coesao / estabilidade", "Forca / estado", "Mouse livre", "D / R", "C / P / B", "M / F", "L / G / H", "3 / 4 / I", "T / O / A", "V / + / -"};
    for(size_t i=0;i<hud.size();++i){
        hud[i].set(nomes[i],std::string(""));
        gui.add(hud[i]);
    }
    gui.unregisterMouseEvents();

    sistemaPoeira.setup(
        ofGetWidth(),
        ofGetHeight()
    );

    sistemaFotos.setup();

    sistemaFragmentos.setup(
        ofGetWidth(),
        ofGetHeight()
    );

    sistemaRostos.setup(
        ofGetWidth(),
        ofGetHeight()
    );

    sistemaOpenCV.setup(
        sistemaPoeira.getCameraWidth(),
        sistemaPoeira.getCameraHeight(),
        ofGetWidth(),
        ofGetHeight()
    );

    sistemaEstadoColetivo.setup();
    shaderOK=revelacao.load("shaders/revelacao.vert","shaders/revelacao.frag");
    ofSoundStreamSettings cfg;
    cfg.setOutListener(this);
    cfg.sampleRate=48000; cfg.bufferSize=256; cfg.numBuffers=4;
    cfg.numInputChannels=0; cfg.numOutputChannels=2;
    audioOK=stream.setup(cfg);
    if(!audioOK) ofLogError("Cavalo")<<"Sem saida de audio a 48 kHz";
    if(!shaderOK) ofLogError("Cavalo")<<"Shader indisponivel: usando alternativa circular";
}

//--------------------------------------------------------------
void ofApp::update() {

    // 1. A poeira é dona única da câmera.
    sistemaPoeira.updateCamera();

    // 2. OpenCV analisa os pixels crus da mesma câmera, sem abrir /dev/video0 novamente.
    sistemaOpenCV.update(
        sistemaPoeira.getCameraPixels(),
        sistemaPoeira.isCameraFrameNew()
    );

    // 3. Fakes e rostos reais entram no mesmo sistema de presença.
    sistemaRostos.update();
    sistemaRostos.adicionarRostosExternos(
        sistemaOpenCV.getRostos()
    );

    const double t=ofGetElapsedTimef();
    std::vector<cavalo::Ponto> pontos;
    for(const auto& r:sistemaRostos.getRostos())
        pontos.push_back({r.id,r.posicao.x,r.posicao.y});
    gestos.atualizar(pontos,t,ofGetWidth()/1024.f);
    sistemaPoeira.updateFlow(gestos.tracos);
    // 4. Estado coletivo calcula L/G/H a partir do conjunto combinado.
    sistemaEstadoColetivo.update(
        sistemaRostos.getRostos()
    );

    if (controleAutomaticoRostos) {
        sistemaFragmentos.setForcaFormacaoExterna(
            sistemaEstadoColetivo.getForcaFormacao()
        );
    }

    // 5. Fragmentos reagem à força final.
    sistemaFragmentos.travado=evento.ativo(t);
    sistemaFragmentos.update();
    const double instante=ofGetElapsedTimef();
    if(evento.atualizar(instante,ofGetLastFrameTime(),sistemaFragmentos.forca(),
                        sistemaFragmentos.erroMaximo())){
        sistemaFragmentos.encaixarAgora();
        som.revelar();
        ofLogNotice("Cavalo")<<"Imagem reunida: evento audiovisual";
    }else if(!evento.ativo(instante)) som.soprar(gestos.sopro);
}

//--------------------------------------------------------------
void ofApp::draw() {

    ofClear(0, 0, 0, 255);

    // Camadas: flow limpo no fundo, fragmentos/fotos, fakes, estado e OpenCV.
    sistemaPoeira.draw();

    sistemaFragmentos.draw(
        &sistemaFotos
    );

    sistemaPoeira.drawRastro();
    float idade=float(ofGetElapsedTimef()-evento.inicio);
    // O primeiro quadro ja mostra o inicio do pulso luminoso.
    const double local=cavalo::Triplo::local(idade);
    const double comprimento=cavalo::Triplo::comprimento(idade);
    if(idade>=0 && idade<cavalo::Evento::duracao && local<comprimento){
        idade=float(3.2*local/comprimento);
        ofPushStyle();
        ofFill(); ofEnableBlendMode(OF_BLENDMODE_ADD);
        float w=ofGetWidth(),h=ofGetHeight();
        if(shaderOK){
            ofSetColor(255);
            revelacao.begin();
            revelacao.setUniform2f("resolution",w,h);
            revelacao.setUniform1f("time",std::max(.016f,idade));
            ofDrawRectangle(0,0,w,h);
            revelacao.end();
        }else{
            ofNoFill();
            ofSetColor(115,198,255,200*(1-idade/3.2f));
            for(int i=0;i<8;i++) ofDrawCircle(w/2,h/2,(i+1)*idade*25);
        }
        ofPopStyle();
    }
    sistemaRostos.draw();

    sistemaOpenCV.drawDebug();
    if(painel){
        atualizarGui();
        ofPushStyle();
        ofEnableBlendMode(OF_BLENDMODE_ALPHA);
        ofSetColor(255);
        gui.draw();
        ofPopStyle();
    }
}

void ofApp::atualizarGui(){
    hud[0]=ofToString(ofGetFrameRate(),1);
    hud[1]=audioOK?(mudo?"MUDO":"ON"):"FALHA";
    hud[2]=controleAutomaticoRostos?"AUTO":"MANUAL";
    hud[3]=evento.ativo(ofGetElapsedTimef())?"REVELACAO":(evento.armado?"PRONTO":"AGUARDA L");
    hud[4]=ofToString(gestos.sopro,2)+" / "+ofToString(gestos.tracos.size());
    hud[5]=ofToString(sistemaFragmentos.erroMaximo(),1);
    hud[6]=ofToString(sistemaFragmentos.getColunas())+"x"+ofToString(sistemaFragmentos.getLinhas())+" / "+ofToString(sistemaFragmentos.getQuantidade());
    hud[7]=ofToString(sistemaFragmentos.forca(),2);
    hud[8]=std::string(sistemaRostos.getFakeAtivo()?"ON ":"OFF ")+ofToString(sistemaRostos.getQuantidadeFake())+"/"+ofToString(sistemaRostos.getMaxRostos());
    hud[9]=std::string(sistemaOpenCV.getAtivo()?"ON / ":"OFF / ")+(sistemaOpenCV.getCascadeCarregado()?"OK":"ERRO");
    hud[10]=ofToString(sistemaOpenCV.getRostos().size())+" / "+ofToString(sistemaRostos.getRostos().size());
    hud[11]=ofToString(sistemaEstadoColetivo.getRostosAtivos())+" / "+ofToString(sistemaEstadoColetivo.getMinRostos());
    hud[12]=ofToString(sistemaEstadoColetivo.getCoesao(),2)+" / "+ofToString(sistemaEstadoColetivo.getEstabilidade(),2);
    float f=sistemaEstadoColetivo.getForcaFormacao();
    hud[13]=ofToString(f,2)+" / "+(f>.72f?"H":(f>.22f?"G":"L"));
    hud[14]=sistemaPoeira.getMouseLivre()?"ON":"OFF";
    hud[15]="GUI / reset total";
    hud[16]="camera / particulas / mouse";
    hud[17]="debug / fullscreen";
    hud[18]="livre / aproximar / formar";
    hud[19]="grid 12 / 16 / fotos";
    hud[20]="fake / OpenCV / auto";
    hud[21]="mudo / tamanho grid";
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {

    if(key=='v'||key=='V'){mudo=!mudo;som.silenciar(mudo);}
    if(key=='d'||key=='D'){
        painel=!painel;
        if(painel) gui.registerMouseEvents(); else gui.unregisterMouseEvents();
    }
    if(key=='r'||key=='R'||key=='3'||key=='4'){
        gestos=cavalo::Gestos{};
        if(!evento.ativo(ofGetElapsedTimef())) evento=cavalo::Evento{};
    }
    sistemaPoeira.keyPressed(key);
    sistemaFragmentos.keyPressed(key);
    sistemaRostos.keyPressed(key);
    sistemaOpenCV.keyPressed(key);

    if (key == 'i' || key == 'I') {
        sistemaFotos.carregarFotos();
    }

    if (key == 'r' || key == 'R') {
        evento=cavalo::Evento{};
        som.reset();
        sistemaEstadoColetivo.setup();
        sistemaFragmentos.reset();
    }

    if (key == 'a' || key == 'A') {
        controleAutomaticoRostos = !controleAutomaticoRostos;
    }
}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h) {

    sistemaPoeira.windowResized(w, h);
    sistemaFragmentos.windowResized(w, h);
    sistemaOpenCV.windowResized(w, h);
}

//--------------------------------------------------------------
void ofApp::mousePressed(
    int x,
    int y,
    int button
) {

    cliqueGui = painel && gui.getShape().inside(x,y);
    if(cliqueGui) return;
    sistemaRostos.mousePressed(
        x,
        y,
        button
    );
}

//--------------------------------------------------------------
void ofApp::mouseDragged(
    int x,
    int y,
    int button
) {

    if(cliqueGui) return;
    sistemaRostos.mouseDragged(
        x,
        y,
        button
    );
}

//--------------------------------------------------------------
void ofApp::mouseReleased(
    int x,
    int y,
    int button
) {

    if(cliqueGui){cliqueGui=false; return;}
    sistemaRostos.mouseReleased(
        x,
        y,
        button
    );
}

void ofApp::audioOut(ofSoundBuffer& b){
    som.bloco(b.getBuffer().data(),int(b.getNumFrames()),int(b.getNumChannels()),48000);
}
void ofApp::exit(){
    if(audioOK){stream.stop();stream.close();}
}
