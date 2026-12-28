#ifdef GL_ES
precision mediump float;
precision mediump int;
#endif

uniform vec2 resolution;
uniform float time;

// controle do flash/strobo
uniform float flashAtivo;
uniform float flashVelocidade;
uniform float flashDuracao;

#define NUM_PARTICLES 100.0


// ------------------------------------
// HASH
// ------------------------------------

float hash(float n) {
    return fract(sin(n) * 43758.5453123);
}


// ------------------------------------
// POSIÇÃO DAS PARTÍCULAS
// ------------------------------------

vec2 particlePosition(float n, float t) {

    float angle = hash(n) * 6.2831;

    float radius = 0.15 + 0.35 * sin(t * 0.7 + n);

    float speed = 0.4 + 0.8 * hash(n + 1.0);

    float x = 0.5 + radius * cos(angle + t * speed);

    float y = 0.5 + radius * sin(angle + t * speed * 1.2);

    return vec2(x, y);
}


// ------------------------------------
// MAIN
// ------------------------------------

void main() {

    vec2 uv = gl_FragCoord.xy / resolution.xy;

    float brilho = 0.0;


    // ------------------------------------
    // PARTÍCULAS
    // ------------------------------------

    for (float i = 0.0; i < NUM_PARTICLES; i++) {

        vec2 pos = particlePosition(i, time);

        float d = distance(uv, pos);

        float particula =
            smoothstep(0.06, 0.0, d);

        brilho += particula;
    }

    brilho = clamp(brilho, 0.0, 1.0);


    // ------------------------------------
    // COR BASE
    // ------------------------------------

    vec3 cor =
        vec3(0.3, 0.7, 1.0) * brilho;


    // ------------------------------------
    // FLASH / STROBO
    // ------------------------------------

    float flash = 0.0;

    if (flashAtivo > 0.5) {

        // strobo rápido
        float pulso =
            step(0.55, sin(time * flashVelocidade));

        // fade do flash
        float fade =
            clamp(
                1.0 - (time / flashDuracao),
                0.0,
                1.0
            );

        flash = pulso * fade;
    }


    // ------------------------------------
    // SOMA FLASH
    // ------------------------------------

    cor += vec3(3.0) * flash;

    float alpha = max(brilho, flash);

    gl_FragColor = vec4(cor, alpha);
}
