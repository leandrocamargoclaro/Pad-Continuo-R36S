#define F 48000
#define N 512
#define PI 3.14159265f
int p[5][6]={{0,65,1,64,15,0},{1,48,1,72,12,0},{2,28,2,62,8,0},{42,24,75,14,38,65},{0,0,0,0,3,1}};
int top[5][6]={{5,100,2,100,100,1},{5,100,2,100,100,1},{5,100,2,100,100,1},{100,100,100,100,100,100},{9,9,9,11,4,17}};
char *tone[]={"Veludo","Cordas","Coral","Vidro","Orgao","Analogico","WAV","Ennui","01 Pads","02 Atmosph.","03 Cinematic","04 Evolving","05 Simple","06 Shimmer","07 Guitar","07 Ambient","08 Wondrous","09 Celestial","10 Luminous","Minor 1","M2 Gregorian","M3 Shadow"};
char *sharp[]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
char *flat[]={"C","Db","D","Eb","E","F","Gb","G","Ab","A","Bb","B"};
char **note=flat;
#ifndef WEB
#include "loops.h"
#endif
#include "bank.h"
int mixer=0,sel=0,param=0,solo=-1;
int playing,pg,row;
#include "master.h"
enum {MIXCOUNT=5};
static inline int mixControl(int l,int m){
 return m<3?l*6+(m==0?1:m+2):31+FXBASE(l)+(m==3?ROOM:ECHO);
}
char *labels[]={"Volume","Cutoff","Ressonancia","Reverb","Eco"};
int live=1;
char *mode[]={"Nota","Quinta","Maior","Menor","7","m7","maj7","m(maj7)","sus2","sus4","7sus4","add9","madd9","9","m9","maj9","dim","m7b5"};
char *suffix[]={"","5","","m","7","m7","maj7","m(maj7)","sus2","sus4","7sus4","add9","madd9","9","m9","maj9","dim","m7b5"};
int ch[18][6]={{1,0},{2,0,7},{3,0,4,7},{3,0,3,7},{4,0,4,7,10},{4,0,3,7,10},{4,0,4,7,11},{4,0,3,7,11},{3,0,2,7},{3,0,5,7},{4,0,5,7,10},{4,0,4,7,14},{4,0,3,7,14},{5,0,4,7,10,14},{5,0,3,7,10,14},{5,0,4,7,11,14},{3,0,3,6},{4,0,3,6,10}};
float cutoff(int v){return 90*powf(100,v*.01f);}
float table[6][2048];
void init(){
 for(int t=0;t<6;t++){
 float peak=0;
 for(int i=0;i<2048;i++){
 float a=2*PI*i/2048,x=0;
 for(int h=1;h<=16;h++){
 float weights[]={1.f/(h*h),1.f/powf(h,.85f),h==1?.8f:h==3?.55f:h==4?.3f:h==7?.18f:.025f,h==1?1:h==5?.32f:h==9?.18f:0,h==1?1:h==2?.6f:h==4?.4f:h==8?.18f:0,(h%2?1.f/h:0)};
 x+=weights[t]*sinf(a*h+(t==1?h*h*.13f:0));}
 table[t][i]=x;peak=fmaxf(peak,fabsf(x));}
 for(int i=0;i<2048;i++)table[t][i]/=peak;}
}
typedef struct{float a,b,lo,hi;} Filter;
#include "crossfade.h"
#include "voicefx.h"
static float wet,master,shine;
static float tail[4][4096],damp[4],ring[4096],up;
static int pos[4],ix;
float oct(int n){return ring[(ix-3072+n)&4095];}
void audio(short *out){
 beginVoices();setInserts();
 equalizer();startFilter();envelopeStart();
 float fb=.5f+.00435f*p[3][2];
 for(int i=0;i<N;i++){
 envelope();wet+=.001f*(p[3][0]*.01f-wet);shine+=.001f*(p[3][1]*.01f-shine);master+=.001f*(p[3][5]*.01f-master);
 float mix[2]={0},layers[3][2]={{0}};
 renderVoices(layers);
 for(int l=0;l<3;l++){
  layers[l][0]*=env;layers[l][1]*=env;
  insertStep(l,layers[l],mix);
 }
 masterLP(mix);
 float scale=.31f;
 float a=0,b=0,d=0,e=0;
 int len[]={2143,2671,3253,3911};
 for(int j=0;j<4;j++)damp[j]+=.32f*(tail[j][pos[j]]-damp[j]);
 a=damp[0];b=damp[1];d=damp[2];e=damp[3];
 int q=ix&2047;float h=abs(q-1024)/1024.f;
 float pitched=oct(q)*(1-h)+oct(q^1024)*h;
 up+=.24f*(pitched-up);
 ring[ix++&4095]=.25f*(a+b+d+e);ix&=4095;
 float rot[]={a+b+d+e,a-b+d-e,a+b-d-e,a-b-d+e};
 for(int j=0;j<4;j++){
 float x=scale*mix[j&1]+.5f*fb*rot[j]+.18f*shine*up;
 tail[j][pos[j]]=x/(1+.12f*fabsf(x));if(++pos[j]>=len[j])pos[j]=0;}
 for(int c=0;c<2;c++){
 float x=scale*mix[c]*(1-.5f*wet)+wet*(c?(b+e):(a+d))*.59f+shine*up*.7f;
 x=toneEQ(x,c)*master;
 out[2*i+c]=30000*x/sqrtf(1+x*x);}
 }
 metering(out);
}
