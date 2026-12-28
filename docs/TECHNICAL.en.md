# Technical documentation

[Português](TECHNICAL.md) | [English](TECHNICAL.en.md)


## Baseline

R09, 28 December 2026. This documentation is based on the R08 ZIP, the R09 updates applied to a working copy, the synchronisation script and the Acer build log. The final source on the artist's computer must still be checked before committing. No application files on that computer were modified during documentation.

## Dependencies

| Component | Role |
|---|---|
| openFrameworks 0.12.0 (Linux) | C++ application |
| OpenGL 4.1, GLSL | Rendering and reveal |
| ofxFlowTools | Optical flow, fluid, particles |
| ofxOpenCv + OpenCV | Haar face detection |
| ofxGui | Diagnostic panel |
| Qt Creator, Qbs, GNU Make | Development and build |
| Webcam and stereo output | Acquisition and playback |

The approved build uses C++20 and local OpenCV libraries. The exact OpenCV version and ofxFlowTools commit must be recorded from the Acer; the log does not establish them. FMOD appears in the openFrameworks linking command, but the artwork's synthesis uses `ofSoundStream`. Check licences before redistributing binary libraries.

## Setup

1. Install openFrameworks 0.12.0 for Linux and its official dependencies.
2. Install compatible `ofxFlowTools`, `ofxOpenCv` and `ofxGui` in the framework's `addons` directory.
3. Place the project in `apps/myApps/cavalo_acer`. Use Project Generator if project files need regeneration.
4. Preserve shaders, cascades and authorised images in `bin/data`.
5. Build from the application root:

```bash
make Debug -j4
cd bin
./cavalo_acer_debug
```

In Qt Creator, open `cavalo_acer.qbs`. If necessary, configure a Custom Executable pointing to `bin/cavalo_acer_debug`, with `bin` as the working directory. In the tested environment, Make updates the executable used by Run. Building directly through Qbs still requires validation.

## Architecture

```text
Webcam (single acquisition)
  ├── SistemaPoeira → optical flow / fluid / particles
  └── SistemaOpenCV → face detection
                         ↓
Mouse simulation → SistemaRostos → combined presences
                         ├── Gestures → trails + breath synthesis
                         └── SistemaEstadoColetivo
                              → cohesion + stability
                              → formation strength
                              → SistemaFragmentos ← SistemaFotos
                              → Event → visual shader + SistemaSom
                                      ↘ ofxGui diagnostics
```

| File/module | Responsibility |
|---|---|
| `main.cpp`, `ofApp.*` | Window, update loop, integration and audio |
| `SistemaPoeira.*` | Single camera acquisition, optical flow, fluid, particles and trails |
| `SistemaOpenCV.*` | Face detection and real presences |
| `SistemaRostos.*`, `RostoPresenca.*` | Real and simulated presences, local IDs and mouse |
| `SistemaEstadoColetivo.*` | Cohesion, stability and formation strength |
| `SistemaFragmentos.*`, `Fragmento.*` | Fragment movement, organisation and alignment |
| `SistemaFotos.*` | Loading numbered images |
| `Interacao.h` | Gestures, temporal sequence and reveal trigger |
| `SistemaSom.h` | Real-time sound synthesis |

## Parameters

- Initial window: 1024 × 768; target 60 FPS, vertical synchronisation enabled.
- Camera: device 0; the same acquisition feeds optical flow and OpenCV.
- Collective state: at least 2 presences, at most 10 considered; average edge-to-edge distance, stability and temporal smoothing.
- Formation: strength ≥ 0.80 and maximum error ≤ 36 px in the approved revision (previously 24 px). The event aligns the fragments and triggers sound in the same logical cycle.
- Event: three pulses starting at 0, 0.455 and 1.270 s; durations of 0.420, 0.780 and 3.200 s; total 4.47 s. Rearms after the event and 1.8 accumulated seconds with strength below 0.15.
- Audio: 48 kHz, 2 output channels, 256 samples per buffer, 4 requested buffers; no audio input.

Perceptual synchronisation was accepted by the artist without instrumental latency measurement. A trigger in the same logical cycle does not establish measured physical simultaneity.

## Controls

| Key | Function |
|---|---|
| D | Diagnostic panel |
| R | Reset fragments, dust, event, sound and simulated presences |
| T | Toggle simulated presences |
| O | Toggle OpenCV |
| A | Automatic/manual control |
| L / G / H | Free, approach, strong formation (manual mode) |
| 3 / 4 | Grid of 12 or 16 fragments |
| I | Reload photos |
| + / - | Grid occupancy |
| C | Toggle camera display |
| P | Particles |
| B | Free mouse |
| M | Fragment diagnostics and mouse flow |
| F | Fullscreen |
| V | Mute |

In simulation mode, clicking creates or selects a presence; dragging moves it. The inspected version starts with simulation enabled. For a real workshop, check T and O. The D panel contains live values and instructions; an X close button is not implemented in the reconstructed R09 source.

## Assets and sensors

`bin/data/fotos_fragmentos/` contains images `A1` through `C4` in the R08 sample; the loader also searches for row D. The 16-fragment grid requires additional material for a complete composition. `bin/data/shaders/` contains particle and reveal shaders; `bin/data/haarcascades/` contains Haar models.

Ultrasonic sensors require separate documentation: model, quantity, microcontroller, firmware, protocol, calibration, sensing field and relationship to collective state. No serial communication, Arduino or ultrasonic calls were found in the inspected sources. Do not claim active integration or specify wiring without the corresponding material.

## Regression tests

- Build and start without errors; check camera, shader and audio.
- Create two or more simulated presences, bring them together, form the image and observe the three pulses; move them apart and test rearming.
- Press R and check that simulated presences disappear and the initial state returns.
- Open/close panel D; test V, F, I and grids 3/4.
- Repeat with real people, different lighting conditions and a projection installation.

There is no evidence of an automated test suite. R09 validation consists of compilation and local perceptual evaluation.

## Reference build environment

| Component | Version |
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

Reference baseline validated on 2026-10-18. System OpenCV version does not establish the linked application version. CUDA, cuDNN and TensorRT are not established requirements. Reference GPU is not a minimum requirement.
