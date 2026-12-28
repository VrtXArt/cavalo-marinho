# Cavalo marinho — Expressão compartilhada

[Português](README.md) | [English](README.en.md)


**FABX Art**  
Arte participativa · Oficina-instalação · Imagem e som interativos · 2026

[English version](README.en.md) · [Documentação técnica](docs/TECHNICAL.md) · [Poética e ética](docs/POETICA_E_ETICA.md) · [Colaboração](CONTRIBUTING.md)

## Uma imagem que ninguém constrói sozinho

Uma imagem permanece inicialmente desconhecida, distribuída em fragmentos. Cada participante recebe uma parte numerada e pode desenhá-la, pintá-la, colori-la ou criar texturas. As contribuições individuais são fotografadas e incorporadas a um ambiente digital no qual os fragmentos adquirem movimento.

Diante da projeção, a presença e o movimento dos participantes transformam o campo visual e sonoro. À medida que as pessoas se aproximam e encontram uma configuração coletiva suficientemente estável, os fragmentos convergem. Surge então o cavalo-marinho, acompanhado de um acontecimento audiovisual.

A obra propõe uma passagem da expressão individual à construção compartilhada: a singularidade de cada contribuição não precisa desaparecer para que uma imagem comum possa existir. A tecnologia não substitui o encontro; oferece condições para que ele adquira uma forma sensível.

## Arte em Fragmentos

A proposta original é uma oficina-instalação destinada a participantes a partir de cinco anos, articulando criação manual, convivência e imagem digital em tempo real. O desenho não é apenas material de entrada: é uma contribuição expressiva que permanece reconhecível no conjunto.

A autoria da concepção artística é de FABX Art. A composição realizada em cada oficina resulta das contribuições de seus participantes. Não se trata de atribuir uma identidade única ao grupo, mas de permitir que diferenças coexistam em uma construção comum.

## Como funciona

- Fragmentos físicos numerados são trabalhados pelos participantes e fotografados para incorporação digital.
- Uma câmera alimenta simultaneamente a análise de movimento e a detecção de rostos por OpenCV.
- O sistema estima proximidade espacial e estabilidade do conjunto de presenças; não identifica pessoas nem interpreta emoções.
- Fragmentos, poeira digital e rastros respondem ao movimento. Um sopro sonoro acompanha deslocamentos detectados.
- A formação completa aciona uma sequência de três pulsos sonoros e visuais, seguida de um período de rearmamento.
- Um modo de simulação por mouse permite experimentar a lógica coletiva sem depender de um grupo diante da câmera.

## Tecnologia e estado atual

A revisão R09 foi compilada em Linux e aprovada pelo artista quanto ao ajuste perceptivo do disparo audiovisual em 28 de dezembro de 2026.

- C++20, openFrameworks 0.12.0, OpenGL 4.1 e GLSL.
- ofxFlowTools (fluxo óptico, fluido e partículas), ofxOpenCv (detecção de rostos), ofxGui (painel de diagnóstico).
- Áudio sintetizado em tempo real, estéreo, 48 kHz; sem necessidade de Pure Data nesta implementação.
- Qt Creator/Qbs e Make para desenvolvimento e compilação.
- Sensores ultrassônicos: frente de investigação e possível extensão da interação física; a integração não está comprovada no código R09 analisado.

Consulte a [documentação técnica](docs/TECHNICAL.md) para instalação, controles e arquitetura.

## Colaboração

Interessa-nos o diálogo com artistas, educadores, desenvolvedores e pesquisadores sobre interação coletiva, acessibilidade, sensores de distância, visão computacional, sistemas sonoros, preservação de contribuições individuais e montagem expositiva. As melhorias técnicas devem respeitar a proposta artística e não transformar a experiência em uma competição ou avaliação de pessoas.

## Autoria, privacidade e direitos

Concepção artística: **FABX Art**. As contribuições visuais das oficinas devem ser creditadas e publicadas somente mediante autorização adequada. A disponibilização do código não implica autorização automática para reutilizar imagens, registros de participantes ou a obra artística. A licença do código e as permissões dos materiais serão explicitadas antes da publicação definitiva.


## Palavras-chave

Arte interativa, arte participativa, arte generativa,
instalação artística, visão computacional, fluxo óptico,
presença coletiva, expressão compartilhada, síntese sonora,
interação audiovisual, programação criativa, arte e tecnologia,
processamento em tempo real, openFrameworks, OpenCV, C++, GLSL.
