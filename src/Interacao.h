#pragma once
#include <algorithm>
#include <cmath>
#include <map>
#include <vector>

namespace cavalo {
struct Ponto {int id; float x,y;};
struct Traco {Ponto a,b; float intensidade;};
class Gestos {
    struct Amostra {Ponto p; double t; float caminho;};
    std::map<int,Amostra> anterior;
public:
    std::vector<Traco> tracos;
    float sopro = 0;
    // Um rastro por identidade. Mede deslocamento no espaço da tela.
    void atualizar(const std::vector<Ponto>& pontos,double agora,float escala){
        std::map<int,Amostra> atuais;
        tracos.clear(); sopro=0;
        escala=std::max(0.25f,escala);
        for(auto p:pontos){
            auto it=anterior.find(p.id);
            Amostra nova{p,agora,0};
            if(it!=anterior.end()){
                auto a=it->second;
                double dt=agora-a.t;
                float d=std::hypot(p.x-a.p.x,p.y-a.p.y)/escala;
                if(dt>0 && dt<0.18 && d<165){
                    // Acumula variações pequenas sem contar o mesmo quadro duas vezes.
                    if(d<2.6f && dt<0.09) nova=a;
                    else if(d>=2.6f && d/dt>32){
                        float v=std::min(1.f,float(d/dt)/350.f);
                        tracos.push_back({a.p,p,v});
                        nova.caminho=a.caminho+d;
                        if(nova.caminho>=7) sopro=std::max(sopro,v);
                    }
                }
            }
            atuais[p.id]=nova;
        }
        anterior.swap(atuais);
    }
};
struct Triplo {
    static int indice(double t){return t<0.455?0:(t<1.270?1:2);}
    static double local(double t){return t-(indice(t)==2?1.270:(indice(t)==1?.455:0.));}
    static double comprimento(double t){return indice(t)==2?3.200:(indice(t)==1?.780:.420);}
};
struct Evento {
    static constexpr double duracao=4.47;
    bool armado=true;
    double livre=0, inicio=-100;
    bool ativo(double t)const{return t-inicio<duracao;}
    bool atualizar(double t,double dt,float forca,float erroMax){
        dt=std::min(0.1,std::max(0.,dt));
        if(!armado){
            livre=(!ativo(t) && forca<0.15f)?livre+dt:0;
            if(livre>=1.8){armado=true; livre=0;}
            return false;
        }
        if(!(forca>=0.80f && erroMax<=36.f)) return false;
        inicio=t; armado=false; return true;
    }
};
}
