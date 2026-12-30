// Exemplo didático independente. C++17, 5 segundos, 24 quadros por segundo.
// Uso: canguru pasta inicio fim largura [dia|tarde] [amostras]
// O intervalo inclui o primeiro e o último quadro. A pasta deve ser nova.
#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>
using namespace std;
namespace fs = std::filesystem;
struct V {
    double x,y,z;
    V operator+(V b) const {return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b) const {return {x-b.x,y-b.y,z-b.z};}
    V operator*(double k) const {return {x*k,y*k,z*k};}
};
double dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V unit(V a){return a*(1/sqrt(dot(a,a)));}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
V color(int c){return {double(c>>16),double(c>>8&255),double(c&255)};}
V mix(V a,V b,double t){return a+(b-a)*t;}
double smooth(double t){t=clamp(t,0.,1.);return t*t*(3-2*t);}
V rot(V p,double x,double y,double z){
    p={p.x,p.y*cos(x)-p.z*sin(x),p.y*sin(x)+p.z*cos(x)};
    p={p.x*cos(y)+p.z*sin(y),p.y,p.z*cos(y)-p.x*sin(y)};
    return {p.x*cos(z)-p.y*sin(z),p.x*sin(z)+p.y*cos(z),p.z};
}
struct Image {
    int w,h;
    vector<V> pix;
    vector<double> depth;
    V eye,front,right,up;
    bool tarde;
    Image(int width,bool sunset):w(width),h(w*9/16),pix(w*h),depth(w*h),tarde(sunset){}
    V project(V p) const {
        V d=p-eye;
        double z=dot(front,d);
        return {w*.5+w*.98*dot(right,d)/z,h*.5-w*.98*dot(up,d)/z,1/z};
    }
    void triangle(V a,V b,V c,V col){
        V u=b-a,v=c-a;
        double area=u.x*v.y-u.y*v.x;
        if(abs(area)<1e-7)return;
        int x0=max(0,int(floor(min({a.x,b.x,c.x})))),x1=min(w-1,int(ceil(max({a.x,b.x,c.x}))));
        int y0=max(0,int(floor(min({a.y,b.y,c.y})))),y1=min(h-1,int(ceil(max({a.y,b.y,c.y}))));
        for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
            double dx=x+.5-a.x,dy=y+.5-a.y;
            double s=(dx*v.y-dy*v.x)/area,t=(dy*u.x-dx*u.y)/area;
            if(s< -1e-7||t< -1e-7||s+t>1.0000001)continue;
            double z=a.z+u.z*s+v.z*t;
            int i=y*w+x;
            if(z>depth[i]){depth[i]=z;pix[i]=col;}
        }
    }
    void box(V center,V size,int rgb,V angle={0,0,0},bool shadow=false){
        V p[8];
        for(int i=0;i<8;i++){
            V d={(i&1?.5:-.5)*size.x,(i&2?.5:-.5)*size.y,(i&4?.5:-.5)*size.z};
            p[i]=center+rot(d,angle.x,angle.y,angle.z);
        }
        static const int side[][4]={{0,4,6,2},{1,3,7,5},{0,1,5,4},{2,6,7,3},{0,2,3,1},{4,5,7,6}};
        V sun=unit(tarde?V{-.9,.53,.46}:V{-.65,1,.55});
        for(auto &q:side){
            V a=p[q[0]],b=p[q[1]],c=p[q[2]],d=p[q[3]];
            V normal=unit(cross(b-a,c-a));
            if(dot(normal,eye-a)<=0)continue;
            double factor=.67+.43*max(0.,dot(normal,sun))+.12*normal.z;
            V col=color(rgb)*factor;
            if(tarde)col={col.x*1.13,col.y*.81,col.z*.68};
            V A=project(a),B=project(b),C=project(c),D=project(d);
            triangle(A,B,C,col);triangle(A,C,D,col);
            if(shadow){
                auto cast=[&](V r){return project({r.x+.55*r.y,.002,r.z-.37*r.y});};
                V shade=color(tarde?0x70413c:0x986b54);
                triangle(cast(a),cast(b),cast(c),shade);triangle(cast(a),cast(c),cast(d),shade);
            }
        }
    }
    void background(double f){
        int horizon=int(project({0,0,-10000}).y);
        V sky=color(tarde?0xbb7383:0x55ace1),air=color(tarde?0xffd494:0xc3ecf2);
        for(int y=0;y<h;y++){
            double t=double(y)/max(1,horizon);
            V c=mix(sky,air,smooth(t));
            if(y>=horizon){
                double a=double(y-horizon)/h;
                c=mix(color(tarde?0xd08771:0x79c9ce),color(tarde?0x674c6f:0x167d94),min(1.,a*1.9));
                c=c*(1+.04*sin(y*1730./w+f*.054));
            }
            fill_n(pix.begin()+y*w,w,c);
        }
        for(int i=0;i<240;i++){
            int y=horizon+int((.003+fmod(i*.3713,1.)*.56)*h);
            if(y<0||y>=h)continue;
            int x=int(fmod(.5+i*.618+f*.00045,1.)*w);
            for(int k=x;k<min(w,x+w*(1+i%6)/220);k++)pix[y*w+k]=mix(pix[y*w+k],air,.44);
        }
        for(int i=0;i<5;i++){
            double x=-9.+4.6*i+.004*f,y=3.15+.48*(i%3);
            box({x,y,-15},{3.3,.38,.9},0xfffdf5);
            box({x-.2,y+.37,-15},{1.45,.66,.8},0xfffdf5);
        }
        for(int i=0;i<27;i++){
            double x=(i-13)*.77,y=.21+.09*(i%3);
            box({x,-.12,-13},{.78,.3,1.55},0xe5cf99);
            if(i%4==0||i%5==0){
                box({x,y/2,-13},{.72,y,.65},0xfde6b2);
                box({x,y+.07,-13},{.84,.17,.8},0xbd4f38);
                box({x,y*.5,-12.66},{.16,.23,.04},0x265864);
            }else{
                box({x,.29,-13},{.12,.66,.16},0x78533a);
                box({x,.66,-13},{.63,.51,.65},0x52865b);
            }
        }
        for(int i=0;i<18;i++){
            double z=3.2-i*.44;
            box({0,-.08,z},{4.15,.16,.424},i%3==0?0xe8b87d:0xd9a367);
            for(int s:{-1,1})box({s*1.87,.001,z},{.045,.002,.045},0x654633);
        }
        for(int s:{-1,1})for(int i=0;i<4;i++){
            double z=2.1-1.94*i;
            box({2.1*s,.04,z},{.3,1.18,.32},0xa26b41);
            box({2.1*s,.64,z},{.36,.08,.37},0xe9b478);
            box({2.1*s,.41,z},{.32,.085,.34},0x805133);
        }
    }
    static double height(double f){
        double t=clamp((f-48)/23.,0.,1.);
        return 4*1.06*t*(1-t);
    }
    static double bend(double f){
        return .38*(smooth((f-15)/21)-smooth((f-41)/7))
             + .27*(smooth((f-71)/5)-smooth((f-76)/12));
    }
    void kangaroo(double f){
        const int fur=0xcd7737,light=0xf8d5a1,dark=0x713c2a,scarf=0x158782;
        double jump=height(f),k=bend(f),yaw=.63;
        // Os pés ficam no cais durante a preparação.
        auto part=[&](V p,V scale,int rgb,double tilt=0,double bank=0){
            box(rot(p,0,yaw,0),scale,rgb,{tilt,yaw,bank},true);
        };
        double hip=.67+jump-k;
        // Três partes da cauda seguem o quadril com atraso progressivo.
        V base={0,hip,-.23};
        for(int i=0;i<3;i++){
            double q=f-3-i;
            V tip={0,.52-.125*i+height(q)-bend(q)*(.75-.24*i),-.81-i*.58};
            V d=tip-base;
            double r=.28-.072*i;
            part((base+tip)*.5,{r,r,sqrt(dot(d,d))+.065},fur,atan2(d.y,-d.z));
            base=tip;
        }
        part({0,hip+.30,.01},{.63,.86,.53},fur,-.12-k*.62);
        part({0,hip+.24,.27},{.44,.65,.12},light,-.10-k*.55);
        part({0,hip+.67,.10},{.7,.16,.63},scarf);
        part({-.25,hip+.5,.36},{.18,.38,.08},scarf,-.1,.3);
        double nod=.21*(smooth((f-94)/9)-smooth((f-106)/10));
        double head=hip+1.+.024*sin(f*.15);
        part({0,head,.14},{.65,.57,.53},fur,0,nod);
        part({0,head-.105,.48},{.41,.26,.34},light);
        part({0,head-.04,.665},{.22,.125,.095},0x48291f);
        double ears=1.04*(smooth((f-44)/10)-smooth((f-54)/10))-.37*(smooth((f-68)/6)-smooth((f-74)/11));
        for(int s:{-1,1}){
            part({s*.245,hip-.135,.02},{.31,.62,.51},fur,.25+k*.6);
            part({s*.25,jump+.10,.23},{.275,.20,.74},dark,-jump*.21);
            part({s*.35,hip+.33,.25},{.16,.41,.18},fur,-.58-jump*.68);
            part({s*.35,hip+.18,.425},{.155,.18,.18},dark);
            double eyeY=head+.015+s*.18*nod;
            part({s*.225,eyeY,.42},{.084,.128,.045},0x211820);
            part({s*.225-.012,eyeY+.033,.449},{.033,.034,.016},0xffffff);
            double z=.08-.245*sin(ears),y=head+.24+.245*cos(ears);
            part({s*.2,y,z},{.18,.555,.16},fur,-ears,-s*.15+nod);
            part({s*.2,y+.084*sin(ears),z+.084*cos(ears)},{.095,.395,.022},0x9c4d39,-ears,-s*.15+nod);
        }
    }
    void render(double f){
        eye={.12,1.5,6.8+.19*height(f)};
        front=unit(V{0,1.28+.60*height(f),0}-eye);
        right=unit(cross(front,{0,1,0}));up=cross(right,front);
        fill(depth.begin(),depth.end(),0);
        background(f);kangaroo(f);
    }
};
int main(int argc,char** argv) try {
    if(argc<5||argc>7)throw runtime_error("Uso: canguru pasta inicio fim largura [dia|tarde] [amostras]");
    int from=stoi(argv[2]),to=stoi(argv[3]),w=stoi(argv[4]),samples=argc>6?stoi(argv[6]):1;
    string luz=argc>5?argv[5]:"dia";
    if(from<0||from>to||to>119||w<160||w>3840||w%32||samples<1||samples>16||(luz!="dia"&&luz!="tarde"))
        throw runtime_error("Use quadros 0 a 119, largura de 160 a 3840 em múltiplos de 32, dia ou tarde e 1 a 16 amostras.");
    fs::path dir=argv[1];
    if(!fs::create_directories(dir))throw runtime_error("Escolha uma pasta de saída nova.");
    Image img(w,luz=="tarde");
    vector<V> sum(img.pix.size());
    vector<unsigned char> bytes(3*sum.size());
    for(int f=from;f<=to;f++){
        fill(sum.begin(),sum.end(),V{});
        for(int j=0;j<samples;j++){
            img.render(f+.5*((j+.5)/samples-.5));
            for(size_t i=0;i<sum.size();i++)sum[i]=sum[i]+img.pix[i];
        }
        size_t p=0;
        for(auto c:sum)for(double n:{c.x,c.y,c.z})bytes[p++]=static_cast<unsigned char>(clamp(n/samples+.5,0.,255.));
        ostringstream name;name<<"q"<<setw(4)<<setfill('0')<<f<<".ppm";
        ofstream out(dir/name.str(),ios::binary);
        out<<"P6\n"<<w<<" "<<img.h<<"\n255\n";
        out.write(reinterpret_cast<const char*>(bytes.data()),bytes.size());out.close();
        if(!out)throw runtime_error("Falha ao salvar o quadro. Confira o espaço livre.");
    }
    return 0;
}catch(const exception& e){cerr<<e.what()<<"\n";return 1;}
