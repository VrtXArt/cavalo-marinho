# Documentação técnica / Technical documentation

[Português](TECHNICAL.md) | [English](TECHNICAL.en.md)


## Baseline / versão de referência

R09, 28/12/2026. Documentação baseada no ZIP R08, na aplicação local dos arquivos de atualização R09 a uma cópia de trabalho e no script de sincronismo, além do relatório de compilação do Acer. O código final existente no computador do artista ainda deve ser conferido antes do commit. Nenhum arquivo do aplicativo foi alterado no computador do artista durante esta documentação.

## Dependências / Dependencies

| Componente | Função / Role |
|---|---|
| openFrameworks 0.12.0 (Linux) | aplicação C++ / C++ application |
| OpenGL 4.1, GLSL | renderização e revelação / rendering and reveal |
| ofxFlowTools | fluxo óptico, fluido, partículas / optical flow, fluid, particles |
| ofxOpenCv + OpenCV | detecção facial Haar / Haar face detection |
| ofxGui | painel de diagnóstico / diagnostic panel |
| Qt Creator, Qbs, GNU Make | desenvolvimento e build / development and build |
| Webcam e saída estéreo | aquisição e reprodução / acquisition and playback |

O build aprovado usa C++20 e bibliotecas OpenCV locais. A versão exata do OpenCV e o commit do ofxFlowTools devem ser registrados a partir do Acer; não foram determinados pelo log. FMOD aparece na linkedição do openFrameworks, mas a síntese da obra usa `ofSoundStream`. Verificar licenças antes de redistribuir bibliotecas binárias.

## Instalação / Setup

1. Instale openFrameworks 0.12.0 para Linux e suas dependências oficiais. / Install openFrameworks 0.12.0 for Linux and its official dependencies.
2. Disponibilize `ofxFlowTools`, `ofxOpenCv` e `ofxGui` na pasta `addons` do framework; confirme compatibilidade com a versão utilizada. / Install compatible addons in the framework's addons directory.
3. Coloque o projeto em `apps/myApps/cavalo_acer`. Use Project Generator se for necessário regenerar os arquivos de projeto. / Place the project in `apps/myApps/cavalo_acer`; regenerate project files if needed.
4. Preserve `bin/data` com shaders, cascades e imagens autorizadas. / Preserve shaders, cascades and authorised images in `bin/data`.
5. Compile a partir da raiz do aplicativo. / Build from the application root:

```bash
make Debug -j4
cd bin
./cavalo_acer_debug
```

Qt Creator: abrir `cavalo_acer.qbs`. Se necessário, configurar Custom Executable para `bin/cavalo_acer_debug`, com `bin` como diretório de trabalho. No ambiente testado, o build via Make atualiza o executável utilizado pelo botão Run. O fluxo de build diretamente pelo Qbs ainda requer validação.

## Arquitetura / Architecture

```text
Webcam (single acquisition)
  ├── SistemaPoeira → optical flow / fluid / particles
  └── SistemaOpenCV → face detection
                         ↓
Mouse simulation → SistemaRostos → combined presences
                         ├── Gestos → trails + breath synthesis
                         └── SistemaEstadoColetivo
                              → cohesion + stability
                              → formation strength
                              → SistemaFragmentos ← SistemaFotos
                              → Evento → visual shader + SistemaSom
                                      ↘ ofxGui diagnostics
```

| Arquivo/módulo | Responsabilidade |
|---|---|
| `main.cpp`, `ofApp.*` | janela, ciclo de atualização, integração e áudio |
| `SistemaPoeira.*` | câmera única, fluxo óptico, fluido, partículas e rastros |
| `SistemaOpenCV.*` | detecção facial e fornecimento de presenças reais |
| `SistemaRostos.*`, `RostoPresenca.*` | presenças reais e simuladas, IDs locais e mouse |
| `SistemaEstadoColetivo.*` | coesão, estabilidade e força de formação |
| `SistemaFragmentos.*`, `Fragmento.*` | movimento, organização e encaixe dos fragmentos |
| `SistemaFotos.*` | carregamento de imagens numeradas |
| `Interacao.h` | gestos, sequência temporal e gatilho de revelação |
| `SistemaSom.h` | síntese sonora em tempo real |

## Parâmetros / Parameters

- Janela inicial 1024 × 768; alvo 60 FPS, sincronização vertical ativa.
- Câmera: dispositivo 0; a mesma aquisição alimenta fluxo e OpenCV.
- Estado coletivo: mínimo de 2 presenças, máximo de 10 consideradas; distância média entre bordas, estabilidade e suavização temporal.
- Formação: força ≥ 0,80 e erro máximo ≤ 36 px na revisão aprovada (anteriormente 24 px). O evento encaixa os fragmentos e dispara o som no mesmo ciclo lógico.
- Evento: três pulsos com inícios em 0, 0,455 e 1,270 s; durações de 0,420, 0,780 e 3,200 s; total 4,47 s. Rearma após o evento e 1,8 s acumulados com força inferior a 0,15.
- Áudio: 48 kHz, 2 canais de saída, 256 amostras por buffer, 4 buffers solicitados; sem entrada de áudio.

O sincronismo perceptivo foi aceito pelo artista, sem medição instrumental de latência. Não confundir disparo no mesmo ciclo lógico com simultaneidade física medida.

## Controles / Controls

| Tecla | Função / Function |
|---|---|
| D | painel de diagnóstico / diagnostic panel |
| R | reiniciar fragmentos, poeira, evento, som e presenças simuladas / reset |
| T | habilitar/desabilitar simulação / toggle simulated presences |
| O | alternar OpenCV / toggle OpenCV |
| A | controle automático/manual / automatic/manual control |
| L / G / H | livre, aproximação, formação forte (modo manual) / free, approach, strong formation |
| 3 / 4 | grade de 12 ou 16 fragmentos / 12 or 16 fragments |
| I | recarregar fotos / reload images |
| + / - | tamanho ocupado pela grade / grid occupancy |
| C | mostrar/ocultar imagem da câmera / toggle camera display |
| P | partículas / particles |
| B | mouse livre / free mouse |
| M | diagnóstico de fragmentos e fluxo do mouse / fragment debug and mouse flow |
| F | tela cheia / fullscreen |
| V | mudo / mute |

Em simulação, clicar cria uma presença ou seleciona uma existente; arrastar desloca a presença. A versão inspecionada inicia com simulação habilitada. Para oficina real, conferir o estado de T e O. O painel D contém valores ao vivo e instruções; botão X de fechamento não está implementado na fonte R09 reconstruída.

## Imagens e sensores / Assets and sensors

`bin/data/fotos_fragmentos/` contém imagens `A1` a `C4` na amostra R08; o carregador também procura a linha D. A grade de 16 exige material adicional para uma composição completa. `bin/data/shaders/` contém shaders de partículas e revelação; `bin/data/haarcascades/` contém modelos Haar.

Sensores ultrassônicos são uma linha a documentar separadamente: modelo, quantidade, microcontrolador, firmware, protocolo, calibração, campo de leitura e relação com o estado coletivo. Não foram encontradas chamadas de comunicação serial, Arduino ou ultrassom nos fontes examinados. Não afirmar integração ativa nem especificar pinagem sem o material correspondente.

## Testes de regressão / Regression tests

- Compilar e iniciar sem erros; verificar câmera, shader e áudio.
- Criar duas ou mais presenças simuladas, aproximar, formar e observar os três pulsos; afastar e testar rearmamento.
- Pressionar R e conferir remoção de presenças simuladas e retorno ao estado inicial.
- Abrir/fechar painel D; testar V, F, I e grades 3/4.
- Repetir com pessoas reais, diferentes condições de iluminação e montagem de projeção.

Não há evidência de suíte automatizada de testes. A validação da R09 é compilação e avaliação perceptiva local.

## Ambiente de compilação de referência

| Componente | Versão |
|---|---|
| Ubuntu | 24.04.5 LTS — x86_64 / X11 |
| openFrameworks | 0.12.0 |
| OpenGL | 4.1 programmable |
| GLSL (ofxFlowTools) | 410 |
| System OpenCV + contrib | 4.14.0 |
| ofxOpenCv | openFrameworks 0.12.0 |
| ofxGui | openFrameworks 0.12.0 |
| ofxFlowTools | ideocentric/master |
| Qt Creator | Reference IDE |

**ofxFlowTools:** https://github.com/ideocentric/ofxFlowTools

**Commit:** `8acc0d49a917a2b98af831201426ba370da83aa7`

**OpenGL:** `settings.setGLVersion(4, 1);`

Ambiente de referência validado em 18/10/2026. A versão do OpenCV do sistema não determina a versão vinculada ao aplicativo. CUDA, cuDNN e TensorRT não são requisitos comprovados. A GPU de referência não constitui requisito mínimo.
