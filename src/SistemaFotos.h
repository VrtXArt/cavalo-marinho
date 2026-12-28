#pragma once

#include "ofMain.h"

class SistemaFotos {

public:

    void setup();

    void carregarFotos();

    bool temFoto(
        const std::string& id
    ) const;

    const ofImage* getFoto(
        const std::string& id
    ) const;

private:

    std::map<std::string, ofImage> fotos;

    std::vector<std::string> extensoes = {
        ".jpg",
        ".jpeg",
        ".png"
    };

    std::string pastaFotos;

    void tentarCarregarFoto(
        const std::string& id
    );
};
