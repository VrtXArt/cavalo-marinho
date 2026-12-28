#include "SistemaFotos.h"

//--------------------------------------------------------------
void SistemaFotos::setup() {

    pastaFotos = "fotos_fragmentos/";

    carregarFotos();
}

//--------------------------------------------------------------
void SistemaFotos::carregarFotos() {

    fotos.clear();

    std::vector<char> linhas = {
        'A',
        'B',
        'C',
        'D'
    };

    for (char linha : linhas) {
        for (int coluna = 1; coluna <= 4; coluna++) {

            std::string id = std::string(1, linha) + ofToString(coluna);

            tentarCarregarFoto(
                id
            );
        }
    }
}

//--------------------------------------------------------------
bool SistemaFotos::temFoto(
    const std::string& id
) const {

    return fotos.find(id) != fotos.end();
}

//--------------------------------------------------------------
const ofImage* SistemaFotos::getFoto(
    const std::string& id
) const {

    auto it = fotos.find(id);

    if (it == fotos.end()) {
        return nullptr;
    }

    return &it->second;
}

//--------------------------------------------------------------
void SistemaFotos::tentarCarregarFoto(
    const std::string& id
) {

    for (const auto& extensao : extensoes) {

        std::string caminho = pastaFotos + id + extensao;

        if (ofFile::doesFileExist(caminho)) {

            ofImage imagem;

            if (imagem.load(caminho)) {

                fotos[id] = imagem;

                ofLogNotice() << "Foto carregada: " << caminho;
                return;
            }
        }
    }

    ofLogNotice() << "Sem foto para fragmento: " << id;
}
