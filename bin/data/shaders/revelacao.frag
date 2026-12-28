#version 410 core
uniform vec2 resolution;
uniform float time;
out vec4 fragColor;
float hash(float n){return fract(sin(n)*43758.5453123);}
void main(){
    // Um único pulso, com alcance proporcional à diagonal da janela.
    vec2 uv=(gl_FragCoord.xy-.5*resolution)/max(1.,length(resolution)*.5);
    float t=clamp(time/3.2,0.,1.);
    float env=smoothstep(0.,.010,t)*(1.-smoothstep(.24,1.,t));
    float r=length(uv);
    float front=1.-exp(-8.*t);
    float pulse=1.18*exp(-13.*t-2.6*r);
    float ring=1.-smoothstep(.005,.065,abs(r-1.08*front));
    float sparks=0.;
    float stretch=1.+3.*exp(-6.*t);
    for(int i=0;i<80;++i){
        float n=float(i);
        float angle=hash(n)*6.2831853+t*(hash(n+3.)-.5)*1.6;
        vec2 axis=vec2(cos(angle),sin(angle));
        float radius=(.17+1.05*hash(n+1.))*front;
        vec2 delta=vec2((dot(uv,axis)-radius)/stretch,dot(uv,vec2(-axis.y,axis.x)));
        float w=.026+.070*hash(n+2.);
        float l=1.-smoothstep(0.,w*w,dot(delta,delta));
        sparks+=l*l;
    }
    vec3 light=vec3(.32,.78,1.)*min(1.3,sparks*1.4)
        +vec3(.48,.86,1.)*ring*.86*exp(-3.*t)+vec3(.95,.98,1.)*pulse;
    fragColor=vec4(min(light,vec3(1.)),.94*env);
}
