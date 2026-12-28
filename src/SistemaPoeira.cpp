#include "SistemaPoeira.h"

//--------------------------------------------------------------
void SistemaPoeira::setup(int larguraJanela, int alturaJanela) {

    windowWidth = larguraJanela;
    windowHeight = alturaJanela;

    densityWidth = 640;
    densityHeight = 360;

    simulationWidth = densityWidth / 2;
    simulationHeight = densityHeight / 2;

    mostrarCamera = false;
    mostrarParticulas = false; // padrão limpo; pode ligar com P
    mostrarMouseFlow = false;
    telaCheia = false;
    cameraFrameNovo = false;

    camera.setDeviceID(0);
    camera.setup(densityWidth, densityHeight, true);

    cameraFbo.allocate(densityWidth, densityHeight, GL_RGBA);
    ftUtil::zero(cameraFbo);
    tinta.allocate(densityWidth,densityHeight,GL_RGBA);
    ftUtil::zero(tinta);

    opticalFlow.setup(simulationWidth, simulationHeight);
    velocityBridgeFlow.setup(simulationWidth, simulationHeight);

    densityBridgeFlow.setup(
        simulationWidth,
        simulationHeight,
        densityWidth,
        densityHeight
    );

    temperatureBridgeFlow.setup(
        simulationWidth,
        simulationHeight
    );

    fluidFlow.setup(
        simulationWidth,
        simulationHeight,
        densityWidth,
        densityHeight
    );

    particleFlow.setup(
        simulationWidth,
        simulationHeight,
        densityWidth,
        densityHeight
    );

    densityMouseFlow.setup(
        densityWidth,
        densityHeight,
        FT_DENSITY
    );

    velocityMouseFlow.setup(
        simulationWidth,
        simulationHeight,
        FT_VELOCITY
    );

    flows.clear();
    mouseFlows.clear();

    flows.push_back(&opticalFlow);
    flows.push_back(&velocityBridgeFlow);
    flows.push_back(&densityBridgeFlow);
    flows.push_back(&temperatureBridgeFlow);
    flows.push_back(&fluidFlow);
    flows.push_back(&particleFlow);
    flows.push_back(&densityMouseFlow);
    flows.push_back(&velocityMouseFlow);

    mouseFlows.push_back(&densityMouseFlow);
    mouseFlows.push_back(&velocityMouseFlow);

    for (auto flow : flows) {
        flow->setVisualizationFieldSize(
            glm::vec2(
                simulationWidth / 2,
                simulationHeight / 2
            )
        );
    }

    reset();
}

//--------------------------------------------------------------
void SistemaPoeira::updateCamera() {

    camera.update();

    cameraFrameNovo = camera.isFrameNew();

    if (cameraFrameNovo) {

        cameraFbo.begin();

        ofClear(0, 0, 0, 255);
        ofEnableBlendMode(OF_BLENDMODE_ALPHA);
        ofSetColor(255, 255, 255, alphaEntradaFlow);

        // Mantém a mesma orientação visual usada pelo flow original.
        // O OpenCV NÃO usa este FBO; ele usa os pixels crus da câmera.
        camera.draw(
            densityWidth,
            0,
            -densityWidth,
            densityHeight
        );

        ofSetColor(255);
        cameraFbo.end();

        opticalFlow.setInput(
            cameraFbo.getTexture()
        );
    }

}
void SistemaPoeira::updateFlow(const std::vector<cavalo::Traco>& tracos) {
    float dt=ofClamp(ofGetLastFrameTime(),0.001f,0.05f);
    for (auto flow : mouseFlows) {
        flow->update(dt);
    }

    opticalFlow.update();

    velocityBridgeFlow.setVelocity(
        opticalFlow.getVelocity()
    );
    velocityBridgeFlow.update(dt);

    densityBridgeFlow.setDensity(
        cameraFbo.getTexture()
    );
    densityBridgeFlow.setVelocity(
        opticalFlow.getVelocity()
    );
    densityBridgeFlow.update(dt);

    temperatureBridgeFlow.setDensity(
        cameraFbo.getTexture()
    );
    temperatureBridgeFlow.setVelocity(
        opticalFlow.getVelocity()
    );
    temperatureBridgeFlow.update(dt);

    fluidFlow.addVelocity(
        velocityBridgeFlow.getVelocity()
    );
    fluidFlow.addDensity(
        densityBridgeFlow.getDensity()
    );
    fluidFlow.addTemperature(
        temperatureBridgeFlow.getTemperature()
    );

    for (auto flow : mouseFlows) {
        if (mouseLivre && flow->didChange()) {
            fluidFlow.addFlow(
                flow->getType(),
                flow->getTexture()
            );
        }
    }

    // Máscara própria: os pontos já vêm espelhados em coordenadas de tela.
    const float agora=ofGetElapsedTimef();
    marcas.erase(std::remove_if(marcas.begin(),marcas.end(),[agora](const Marca& m){
        return agora-m.t>.68f;
    }),marcas.end());
    for(const auto& r:tracos) marcas.push_back({r.b.x,r.b.y,agora,r.intensidade});
    tinta.begin();
    ofClear(0,0,0,0);
    ofPushStyle();
    ofFill();
    ofEnableBlendMode(OF_BLENDMODE_ADD);
    for(const auto& r:tracos){
        float sx=float(densityWidth)/std::max(1,windowWidth);
        float sy=float(densityHeight)/std::max(1,windowHeight);
        float dx=(r.b.x-r.a.x)*sx, dy=(r.b.y-r.a.y)*sy;
        int passos=std::min(24,1+int(std::hypot(dx,dy)/5));
        for(int i=1;i<=passos;i++){
            float u=float(i)/passos;
            float x=r.a.x*sx+u*dx, y=r.a.y*sy+u*dy;
            for(int j=1;j<=5;j++){
                ofSetColor(200,230,255,10+int(20*r.intensidade));
                ofDrawCircle(x,y,j*(2.5f+1.5f*r.intensidade));
            }
        }
    }
    ofPopStyle();
    tinta.end();
    if(!tracos.empty()) fluidFlow.addDensity(tinta.getTexture(),0.85f);
    fluidFlow.update(dt);

    if (mostrarParticulas) {

        particleFlow.setSpeed(
            fluidFlow.getSpeed()
        );
        particleFlow.setFlowVelocity(
            opticalFlow.getVelocity()
        );

        for (auto flow : mouseFlows) {
            if (
                mouseLivre && flow->didChange() &&
                flow->getType() == FT_VELOCITY
            ) {
                particleFlow.addFlowVelocity(
                    flow->getTexture()
                );
            }
        }

        particleFlow.setFluidVelocity(
            fluidFlow.getVelocity()
        );
        particleFlow.setObstacle(
            fluidFlow.getObstacle()
        );
        particleFlow.update(dt);
    }
}

//--------------------------------------------------------------
void SistemaPoeira::draw() {

    ofPushStyle();

    if (mostrarCamera) {
        ofEnableBlendMode(OF_BLENDMODE_DISABLED);
        ofSetColor(255);
        // Imagem espelhada direta. O FBO atenuado fica exclusivo do fluxo.
        camera.draw(windowWidth,0,-windowWidth,windowHeight);
    }

    ofEnableBlendMode(mostrarCamera ? OF_BLENDMODE_ADD : OF_BLENDMODE_ALPHA);
    ofSetColor(255, 255, 255, mostrarCamera ? 38.f : alphaFluidDraw);
    fluidFlow.draw(
        0,
        0,
        windowWidth,
        windowHeight
    );

    if (mostrarParticulas) {
        ofEnableBlendMode(OF_BLENDMODE_ADD);
        ofSetColor(255, 255, 255, alphaParticleDraw);
        particleFlow.draw(
            0,
            0,
            windowWidth,
            windowHeight
        );
    }

    if (mostrarMouseFlow) {
        ofEnableBlendMode(OF_BLENDMODE_ALPHA);
        ofSetColor(255, 255, 255, 180);
        densityMouseFlow.draw(
            0,
            0,
            windowWidth,
            windowHeight
        );
        velocityMouseFlow.draw(
            0,
            0,
            windowWidth,
            windowHeight
        );
    }

    ofEnableBlendMode(OF_BLENDMODE_ALPHA);
    ofSetColor(255);

    ofPopStyle();
}

//--------------------------------------------------------------
void SistemaPoeira::keyPressed(int key) {

    if (key=='b'||key=='B') mouseLivre=!mouseLivre;
    if (key == 'c' || key == 'C') {
        mostrarCamera = !mostrarCamera;
    }

    if (key == 'p' || key == 'P') {
        mostrarParticulas = !mostrarParticulas;
        if (mostrarParticulas) {
            particleFlow.reset();
        }
    }

    if (key == 'm' || key == 'M') {
        mostrarMouseFlow = !mostrarMouseFlow;
    }

    if (key == 'r' || key == 'R') {
        reset();
    }

    if (key == 'f' || key == 'F') {
        telaCheia = !telaCheia;
        ofSetFullscreen(telaCheia);
    }
}

//--------------------------------------------------------------
void SistemaPoeira::windowResized(int w, int h) {

    windowWidth = w;
    windowHeight = h;
}

//--------------------------------------------------------------
void SistemaPoeira::reset() {
    marcas.clear();

    for (auto flow : flows) {
        flow->reset();
    }
}

//--------------------------------------------------------------
const ofPixels& SistemaPoeira::getCameraPixels() const {

    return camera.getPixels();
}

//--------------------------------------------------------------
bool SistemaPoeira::isCameraFrameNew() const {

    return cameraFrameNovo;
}

//--------------------------------------------------------------
int SistemaPoeira::getCameraWidth() const {

    return densityWidth;
}

//--------------------------------------------------------------
int SistemaPoeira::getCameraHeight() const {

    return densityHeight;
}

void SistemaPoeira::drawRastro(){
    // Segunda passagem suave para a trilha continuar visível sobre fotos opacas.
    ofPushStyle();
    ofEnableBlendMode(OF_BLENDMODE_ADD);
    ofSetColor(255,255,255,65);
    fluidFlow.draw(0,0,windowWidth,windowHeight);
    ofSetColor(255,255,255,170);
    tinta.draw(0,0,windowWidth,windowHeight);
    // Grãos com memória breve, independentes da dissipação do fluido.
    const float agora=ofGetElapsedTimef();
    ofFill();
    for(const auto& m:marcas){
        float idade=ofClamp((agora-m.t)/.68f,0.f,1.f);
        float k=(1-idade)*(1-idade);
        ofSetColor(210,232,255,(80+100*m.intensidade)*k);
        for(int i=0;i<6;i++){
            float a=2.39996f*i+13.f*m.t;
            float r=(3+i*2)*(1+idade*1.5f);
            ofDrawCircle(m.x+std::cos(a)*r,m.y+std::sin(a)*r-idade*15,1.2f+k);
        }
    }
    ofPopStyle();
}
