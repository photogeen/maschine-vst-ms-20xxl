#include <cstdio>
#include <cmath>
#include <algorithm>
#include <string>
#include <cstring>
#include <dlfcn.h>
#include "controls.h"
static std::string resources(){
 Dl_info info{};
 if(!dladdr((void*)&resources,&info))return "";
 std::string path(info.dli_fname);return path.substr(0,path.rfind('/'))+"/../Resources";
}
extern "C" void cc_restore(void*,const uint8_t*,int);
#include "engine.h"
struct Core{
 const mpc_engine_t*e=mpc_engine();void* h=e->create(nullptr);
 ~Core(){e->destroy(h);}
 void recall(int j){
 for(int k=0;k<28;k++)e->set_param(h,cables[k],"0");
 for(int k=0;k<68;k++)setraw(seq[k],steps[j][k]);
 }
 void setraw(const char*k,double v){char b[48];snprintf(b,sizeof b,"%.7f",v);e->set_param(h,k,b);}
 void set(int i,double v){setraw(keys[i],stepped[i]?round(v):v);}
 void midi(const uint8_t*m){e->midi(h,m,3);}
 void render(float*out,int n){int16_t b[256]{};e->render(h,b,n);for(int i=0;i<2*n;i++)out[i]=b[i]/32768.f;}
};
struct Synth:Core{
 double ratio=1,phase=0,bpm=0;bool running=false;float level=1,pan=.5,prev[2]{},next[2]{};
};
extern "C" {
Synth* ju_new(){return new Synth{};}
void ju_drop(Synth*p){delete p;}
void ju_newrate(Synth*p,double rate){p->ratio=(MODEL==3?38461.5384615:44100.)/rate;p->phase=0;}
void ju_recall(Synth*p,int j){p->recall(j);}
void ju_set(Synth*p,int i,float x){
 auto k=keys[i];double v=lo[i]+x*(hi[i]-lo[i]);int value=lround(v);
 if(!strcmp(k,"level"))p->level=v;
 else if(MODEL!=3&&!strcmp(k,"pan"))p->pan=x;
 else if(!strcmp(k,"panic")||!strcmp(k,"mod")||!strcmp(k,"pitch")||!strcmp(k,"pedal")){
  uint8_t m[3]={176,1,(uint8_t)value};
  if(*k=='p'&&k[1]=='i'){value+=8192;m[0]=224;m[1]=value&127;m[2]=value>>7;}
  if(*k=='p'&&k[1]=='e'){m[1]=64;m[2]=127*value;}
  if(*k=='p'&&k[1]=='a'){if(!value)return;m[1]=123;m[2]=0;}
  p->midi(m);
 }else p->set(i,v);
}
void ju_midi(Synth*p,const uint8_t*m){p->midi(m);}
void ju_song(Synth*p,double beat,double bpm,int playing){
 if(bpm>1&&p->bpm!=bpm){p->setraw("lfo_bpm",bpm);p->bpm=bpm;}
 if(p->running!=bool(playing)){p->setraw("transport",playing);p->running=playing;}
}
void ju_render(Synth*p,float*l,float*r,int n){
 unsigned csr=__builtin_ia32_stmxcsr();__builtin_ia32_ldmxcsr(csr|0x8040);
 float b[256]{};int count=int(p->phase+n*p->ratio);if(count)p->render(b,count);
 int j=0;float a=p->level*std::min(1.f,2-2*p->pan),z=p->level*std::min(1.f,2*p->pan);
 for(int i=0;i<n;i++){
  double t=p->phase+(i+1)*p->ratio;
  while(j<int(t)){for(int c=0;c<2;c++){p->prev[c]=p->next[c];p->next[c]=b[2*j+c];}j++;}
  float f=t-j;l[i]=a*(p->prev[0]+f*(p->next[0]-p->prev[0]));r[i]=z*(p->prev[1]+f*(p->next[1]-p->prev[1]));
 }
 p->phase+=n*p->ratio-count;__builtin_ia32_ldmxcsr(csr);
}
}
#if defined(__linux__) && defined(__GLIBC__)
extern "C" void* __dso_handle;
extern "C" void __cxa_finalize(void*);
__attribute__((destructor)) static void finalize_module(){__cxa_finalize(&__dso_handle);}
#endif
