#include "../Source/DSP/TuneEngine.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Wav { double sr=0; int ch=0; std::vector<std::vector<float>> x; };
static uint16_t r16(std::istream& s){ unsigned char b[2]{}; s.read((char*)b,2); return (uint16_t)(b[0]|(b[1]<<8)); }
static uint32_t r32(std::istream& s){ unsigned char b[4]{}; s.read((char*)b,4); return (uint32_t)b[0]|((uint32_t)b[1]<<8)|((uint32_t)b[2]<<16)|((uint32_t)b[3]<<24); }
static void w16(std::ostream& s,uint16_t v){ char b[2]={(char)(v&255),(char)(v>>8)}; s.write(b,2); }
static void w32(std::ostream& s,uint32_t v){ char b[4]={(char)v,(char)(v>>8),(char)(v>>16),(char)(v>>24)}; s.write(b,4); }
static bool load(const std::string& p,Wav& a){ std::ifstream f(p,std::ios::binary); char id[4]; f.read(id,4); if(!f||memcmp(id,"RIFF",4))return false; r32(f); f.read(id,4); if(memcmp(id,"WAVE",4))return false; uint16_t fmt=0,ch=0,bits=0; uint32_t sr=0,bytes=0; while(f){ f.read(id,4); if(!f)break; auto n=r32(f); auto next=f.tellg()+(std::streamoff)(n+(n&1)); if(!memcmp(id,"fmt ",4)){fmt=r16(f);ch=r16(f);sr=r32(f);r32(f);r16(f);bits=r16(f);} else if(!memcmp(id,"data",4)){bytes=n;break;} f.seekg(next);} if(fmt!=1||bits!=16||ch<1||ch>2||!bytes)return false; a.sr=sr;a.ch=ch;size_t frames=bytes/(2*ch);a.x.assign(ch,std::vector<float>(frames));for(size_t i=0;i<frames;i++)for(int c=0;c<ch;c++)a.x[c][i]=(int16_t)r16(f)/32768.0f;return !!f; }
static bool save(const std::string& p,const Wav& a){ std::ofstream f(p,std::ios::binary); uint32_t data=(uint32_t)(a.x[0].size()*a.ch*2); f.write("RIFF",4);w32(f,36+data);f.write("WAVEfmt ",8);w32(f,16);w16(f,1);w16(f,(uint16_t)a.ch);w32(f,(uint32_t)a.sr);w32(f,(uint32_t)a.sr*a.ch*2);w16(f,(uint16_t)(a.ch*2));w16(f,16);f.write("data",4);w32(f,data);for(size_t i=0;i<a.x[0].size();i++)for(int c=0;c<a.ch;c++){float v=std::clamp(a.x[c][i],-1.0f,0.999969f);w16(f,(uint16_t)(int16_t)std::lrint(v*32768.0f));}return !!f; }
static Wav render(const Wav& in,int key,int scale,int mode){
 aura::TuneEngine e; e.prepare(in.sr,in.ch,false,6); int latency=e.getLatencySamples(); aura::TuneSettings s; s.key=key;s.scale=scale;s.correction=true;s.manualNotes.fill(true);s.range=6;s.lowLatency=false;s.mix=1.0f;s.formantSt=0.0f;s.formantMode=0;
 if(mode==0){s.retuneMs=48;s.transitionMs=85;s.humanize=0.38f;s.flexTune=0.28f;s.toleranceCents=10.0f;s.toleranceMs=0.0f;s.correctionAmount=0.68f;s.vibrato=1.0f;s.vibratoOn=true;}
 else if(mode==1){s.retuneMs=1.0f;s.transitionMs=18.0f;s.humanize=0.0f;s.flexTune=0.0f;s.toleranceCents=0.0f;s.toleranceMs=0.0f;s.correctionAmount=1.0f;s.vibrato=0.55f;s.vibratoOn=true;}
 else if(mode==2){s.retuneMs=12.0f;s.transitionMs=38.0f;s.humanize=0.18f;s.flexTune=0.10f;s.toleranceCents=4.0f;s.toleranceMs=0.0f;s.correctionAmount=0.84f;s.vibrato=0.85f;s.vibratoOn=true;}
 else {s.retuneMs=0.1f;s.transitionMs=0.1f;s.humanize=0.0f;s.flexTune=0.0f;s.toleranceCents=0.0f;s.toleranceMs=0.0f;s.correctionAmount=1.0f;s.vibrato=0.0f;s.vibratoOn=false;}
 e.setSettings(s); Wav out=in; for(auto& c:out.x)c.assign(in.x[0].size(),0.0f);
 std::vector<std::vector<float>> work=in.x; for(auto& c:work)c.resize(c.size()+latency,0.0f);
 const int block=256; for(size_t off=0;off<work[0].size();off+=block){int n=(int)std::min((size_t)block,work[0].size()-off);std::array<float*,2> ptr{};for(int c=0;c<in.ch;c++)ptr[c]=work[c].data()+off;e.process(ptr.data(),in.ch,n);}
 for(int c=0;c<in.ch;c++)for(size_t i=0;i<out.x[c].size();i++)out.x[c][i]=work[c][i+(size_t)latency];return out;
}
int main(int argc,char**argv){if(argc!=5){std::cerr<<"usage input.wav output_dir key scale\n";return 2;}Wav a;if(!load(argv[1],a)){std::cerr<<"unsupported wav\n";return 2;}std::string dir=argv[2];int key=std::stoi(argv[3]),scale=std::stoi(argv[4]);
 aura::TuneEngine keyEngine; keyEngine.prepare(a.sr,a.ch,false,6); aura::TuneSettings ks; ks.scale=13; ks.manualNotes.fill(true); ks.correction=true; keyEngine.setSettings(ks); int klat=keyEngine.getLatencySamples(); auto kw=a.x; for(auto& c:kw)c.resize(c.size()+klat,0.0f); for(size_t off=0;off<kw[0].size();off+=256){int n=(int)std::min((size_t)256,kw[0].size()-off);std::array<float*,2> ptr{};for(int c=0;c<a.ch;c++)ptr[c]=kw[c].data()+off;keyEngine.process(ptr.data(),a.ch,n);} auto ke=aura::TuneEngine::estimateKey(keyEngine.getNoteHistogram()); std::cout<<"AUTO_KEY key="<<ke.key<<" scale="<<ke.scale<<" alt="<<ke.altKey<<":"<<ke.altScale<<" confidence="<<ke.confidence<<" reliable="<<ke.reliable<<" voiced_seconds="<<ke.seconds<<"\n"; if(!save(dir+"_ORIGINAL.wav",a))return 3; const char* names[]={"NATURAL","HARD_TUNE","INTERMEDIARIO","100PCT"};for(int m=0;m<4;m++){auto y=render(a,key,scale,m);if(!save(dir+"_MIXAURA_"+names[m]+".wav",y))return 4;double peak=0,rms=0;for(auto&c:y.x)for(float v:c){peak=std::max(peak,(double)std::abs(v));rms+=(double)v*v;}rms=std::sqrt(rms/(y.x[0].size()*y.ch));std::cout<<names[m]<<" peak="<<peak<<" rms="<<rms<<" frames="<<y.x[0].size()<<"\n";}std::cout<<"format="<<a.sr<<"Hz ch="<<a.ch<<" duration="<<(double)a.x[0].size()/a.sr<<"s key="<<key<<" scale="<<scale<<"\n";}
