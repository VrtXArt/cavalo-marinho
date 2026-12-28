#pragma once
#include <atomic>
#include <cmath>
#include <cstdint>
#include <algorithm>
#include "Interacao.h"

namespace cavalo {
// Apenas a thread de áudio altera a voz. O vídeo envia comandos atômicos.
class SistemaSom {
    std::atomic<int> pedido{0};
    std::atomic<bool> mudo{false};
    enum class Voz { silencio, sopro, explosao };
    Voz voz=Voz::silencio;
    uint32_t estado=47651;
    int amostra=0, sustentar=0, rampa=0;
    float alvo=0;
    float ganho=0, volume=1, baixo=0, alto=0, fase=0;
    float vogal=0;
    float arco=0, agudo=0, estalo=0, passo=0;
    int intervalo=0;
    float descarga(float t,float n,int taxa){
        if(t>=3.20f) return 0;
        if(--intervalo<=0){
            // Rajadas irregulares: faíscas mais espaçadas no fim.
            float sorte=.5f+.5f*ruido();
            intervalo=int(taxa*(.009f+(.045f+.14f*t)*sorte*sorte));
            passo=6.2831853f*(850.f+2300.f*(.5f+.5f*ruido()))/taxa;
            estalo=1;
        }
        agudo+=.68f*(n-agudo);
        arco+=passo*(.38f+.75f*estalo+.09f*n);
        if(arco>6.2831853f) arco-=6.2831853f;
        float corpo=.32f*(agudo-baixo)+.145f*std::sin(arco);
        float y=estalo*corpo+.108f*(agudo-baixo);
        estalo*=.9986f;
        return y*std::exp(-1.20f*t)*std::min(1.f,(3.20f-t)*10.f);
    }
    float ruido(){
        estado^=estado<<13; estado^=estado>>17; estado^=estado<<5;
        return (estado>>8)*(2.f/16777216.f)-1.f;
    }
    void iniciar(Voz v,float g){
        vogal=arco=agudo=estalo=passo=0; intervalo=0;
        voz=v; ganho=g; baixo=alto=fase=0; amostra=0;
    }
public:
    void silenciar(bool valor){mudo.store(valor);}
    void soprar(float energia){
        if(energia<=0) return;
        // Atualiza o controle da única voz sem enfileirar sons.
        int atual=pedido.load();
        while(atual>=0 && !pedido.compare_exchange_weak(atual,20+int(std::min(1.f,energia)*80))) {}
    }
    void revelar(){pedido.store(-1);}
    void reset(){pedido.store(-2);}
    void bloco(float* out,int frames,int canais,int taxa){
        int cmd=pedido.exchange(0);
        int fade=std::max(1,taxa/500);
        if(cmd==-2){
            iniciar(Voz::silencio,0);
            rampa=0; sustentar=0; alvo=0;
        } else if(cmd==-1 && voz!=Voz::explosao){
            if(voz==Voz::sopro) rampa=fade;
            else iniciar(Voz::explosao,1);
        } else if(cmd>0 && voz!=Voz::explosao && !rampa){
            if(voz==Voz::silencio) iniciar(Voz::sopro,0);
            alvo=cmd*.01f;
            sustentar=taxa*65/1000;
        }
        float destino=mudo.load()?0.f:1.f;
        for(int i=0;i<frames;i++){
            float y=0;
            volume+=(destino-volume)*0.003f;

            if(voz!=Voz::silencio){
                float t=float(amostra++)/taxa;
                bool s=voz==Voz::sopro;
                float n=ruido();
                baixo+=(n-baixo)*(s?0.063f:0.105f);
                alto+=(baixo-alto)*0.013f;
                if(s){
                    if(sustentar>0) --sustentar; else alvo=0;
                    ganho+=(alvo-ganho)/(taxa*(alvo>ganho?.012f:.042f));
                    y=.26f*ganho*(baixo-alto);
                    amostra=0;
                }else{
                    // Três ataques de uma só voz, com dois espaços de 35 ms.
                    const double agora=double(amostra-1)/taxa;
                    const int pulso=Triplo::indice(agora);
                    const float local=float(Triplo::local(agora));
                    const float fim=float(Triplo::comprimento(agora));
                    const float total=t;
                    t=local;
                    if(std::abs(t)<.5f/taxa){
                        vogal=arco=agudo=estalo=passo=baixo=alto=fase=0;
                        intervalo=0;
                    }
                    // Ataque curto com entrada arredondada e transiente na mesma voz.
                    float u=std::min(1.f,t/.003f);
                    float ataque=u*u*(3.f-2.f*u);
                    float impacto=.48f*std::exp(-t*16.f)*std::sin(fase)
                                 +.22f*std::exp(-t*41.f)*(n-baixo);
                    fase+=6.2831853f*(54+114*std::exp(-t*8))*(pulso==1?1.13f:1.f)/taxa;
                    // Ar sustentado acima do corpo grave, com queda progressiva.
                    float eletrico=descarga(t,n,taxa);
                    float ar=.115f*(n-agudo+.55f*(agudo-baixo))
                        *std::exp(-t*(pulso==2?.69f:.86f));
                    if(pulso==2) ar+=(n-agudo)*.095f*std::min(1.f,t*6.f)*std::exp(-t*.64f);
                    if(pulso==2){
                        // iii -> uuu: brilho recua e a ressonância desce.
                        float q=std::min(1.f,std::max(0.f,(t-.40f)/1.72f));
                        q=q*q*(3.f-2.f*q);
                        vogal+=6.2831853f*(1060.f-838.f*q+5.f*std::sin(18.f*t))/taxa;
                        if(vogal>6.2831853f) vogal-=6.2831853f;
                        ar*=1.f-.94f*q;
                        eletrico*=1.f-.86f*q;
                        ar+=std::min(1.f,t*3.f)*(.014f+.083f*q)*
                            (std::sin(vogal)+.19f*std::sin(2.f*vogal)+.65f*baixo)
                            *std::exp(-.65f*std::max(0.f,t-2.f));
                    }
                    y=ataque*(ar+eletrico+impacto+.20f*std::sin(fase)*std::exp(-t*3.8f)
                      +.46f*(baixo-alto)*std::exp(-t*1.7f))
                      *std::min(1.f,std::max(0.f,(fim-t)/(pulso==2?.65f:.055f)));
                    t=total;
                }
                if(rampa>0){
                    y*=float(rampa)/fade;
                    if(--rampa==0) iniciar(Voz::explosao,1);
                }else if(s ? (alvo==0 && ganho<.0001f) : (t>=cavalo::Evento::duracao)){
                    voz=Voz::silencio;
                }
            }
            y=.65f*std::tanh(y)*volume;
            for(int c=0;c<canais;c++) out[i*canais+c]=y;
        }
    }
};
}
