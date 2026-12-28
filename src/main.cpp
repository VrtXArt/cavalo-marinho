#include "ofMain.h"
#include "ofApp.h"

//========================================================================
int main() {

    ofGLWindowSettings settings;

    settings.setGLVersion(4, 1);

    settings.setSize(1024, 768);
    settings.windowMode = OF_WINDOW;

    auto window = ofCreateWindow(settings);

    ofRunApp(window, make_shared<ofApp>());
    ofRunMainLoop();
}
