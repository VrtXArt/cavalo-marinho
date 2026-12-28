# Cavalo marinho — Shared Expression

[Português](README.md) | [English](README.en.md)


**FABX Art**  
Participatory art · Workshop-installation · Interactive image and sound · 2026

[Português](README.md) · [Technical documentation](docs/TECHNICAL.en.md) · [Poetics and ethics](docs/POETICA_E_ETICA.en.md) · [Contributing](CONTRIBUTING.en.md)

## An image no one builds alone

An initially unknown image is distributed across numbered fragments. Each participant can draw, paint, colour or create textures on a fragment. Individual contributions are photographed and incorporated into a digital environment where the fragments move.

In front of the projection, participants' presence and movement transform the visual and sonic field. As people approach one another and establish a sufficiently stable collective configuration, the fragments converge. A seahorse emerges, accompanied by an audiovisual event.

The work proposes a passage from individual expression to shared construction. Individual differences need not disappear for a common image to exist. Technology does not replace the encounter; it provides conditions for the encounter to acquire a perceptible form.

## Art in Fragments

The original proposal is a workshop-installation for participants aged five and above, connecting manual creation, social interaction and real-time digital imagery. Drawing is not merely input data: each contribution remains an expressive part of the whole.

The artistic conception is by FABX Art. Each workshop composition emerges from its participants' contributions. Shared expression does not require a single collective identity.

## How it works

- Participants create on numbered physical fragments, which are photographed and incorporated into the digital environment.
- A single camera feeds motion analysis and OpenCV face detection.
- The software estimates spatial proximity and stability across detected presences; it does not identify people or infer emotions.
- Fragments, digital dust and trails respond to motion. A breath-like sound follows detected displacement.
- Completion triggers three audiovisual pulses, followed by a rearming period.
- A mouse-driven simulation mode supports testing without a group in front of the camera.

## Technology and current status

Revision R09 was compiled on Linux and its perceptual audiovisual timing adjustment was accepted by the artist on 28 December 2026.

- C++20, openFrameworks 0.12.0, OpenGL 4.1 and GLSL.
- ofxFlowTools (optical flow, fluid and particles), ofxOpenCv (face detection), ofxGui (diagnostic panel).
- Real-time stereo synthesis at 48 kHz; Pure Data is not required by this implementation.
- Qt Creator/Qbs and Make for development and builds.
- Ultrasonic distance sensors are a research direction and possible physical-interaction extension; their integration is not established in the inspected R09 source.

See the [technical documentation](docs/TECHNICAL.en.md) for setup, architecture and controls.

## Collaboration

We welcome dialogue with artists, educators, developers and researchers on collective interaction, accessibility, distance sensing, computer vision, sound systems, preservation of individual contributions and exhibition setups. Technical improvements should respect the artistic proposal rather than turn the experience into a competition or assessment of people.

## Authorship, privacy and rights

Artistic conception: **FABX Art**. Workshop contributions should be credited and published only with appropriate permission. Publishing source code does not automatically grant permission to reuse images, participant records or the artwork itself. Code licensing and asset permissions must be clarified before definitive publication.


## Keywords

Interactive art, participatory art, generative art,
installation art, computer vision, optical flow,
collective presence, shared expression, sound synthesis,
audiovisual interaction, creative coding, art and technology,
real-time processing, openFrameworks, OpenCV, C++, GLSL.
