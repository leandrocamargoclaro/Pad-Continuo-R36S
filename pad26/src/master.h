// Globals matching the indices of the browser preset, starting at 31.
// 7 EQ gains in dB, master cutoff and resonance, decay, sustain, bypass.
enum {ROOM, TAIL, ECHO, TIME, FEEDBACK, FXCOUNT};
enum {CUT=7, RES, DEC, SUS, BYPASS, FADE_TIME, OVERLAP, LEGACY_COUNT,
      EXTRAS=LEGACY_COUNT+3*FXCOUNT};
#define FXBASE(l) (LEGACY_COUNT+(l)*FXCOUNT)
#define DEFAULT_INSERT 0,65,0,35,32
#define INIT_EXTRAS {0,0,0,0,0,0,0,83,14,11,82,0,20,100, \
                     DEFAULT_INSERT,DEFAULT_INSERT,DEFAULT_INSERT}
int ext[EXTRAS]=INIT_EXTRAS;
const int hz[7]={63,160,400,1000,2500,6300,16000};
static int hi(int i){return i<7?12:i==BYPASS?1:i>=LEGACY_COUNT&&(i-LEGACY_COUNT)%FXCOUNT==FEEDBACK?80:100;}
static int lo(int i){return i<7?-12:i==FADE_TIME?1:i>=LEGACY_COUNT&&(i-LEGACY_COUNT)%FXCOUNT==TIME?5:0;}
static float seconds(int v){return .06f*(1+v);}
static float frequency(float v){return 60.f*powf(300.f,.01f*v);}
typedef struct {float a1,a2,b0,b1,b2,z1[2],z2[2],db;} Bell;
static Bell bells[7];
// Peaking filters with constant Q. Smooth the requested gains at each block.
static void equalizer(void){
 for(int b=0;b<7;b++){
  Bell *u=bells+b;
  float d=ext[b]-u->db;
  if(!d && u->b0!=0)continue;
  u->db+=fabsf(d)<.005f?d:.25f*d;
  float w=2*PI*hz[b]/F, A=powf(10.f,u->db/40.f),alpha=sinf(w)/(2*1.05f),r=1/(1+alpha/A);
  u->a1=u->b1=-2*cosf(w)*r;u->a2=(1-alpha/A)*r;
  u->b0=(1+alpha*A)*r;u->b2=(1-alpha*A)*r;
 }
}
static inline float toneEQ(float x,int c){
 for(int b=0;b<7;b++){
  Bell *u=bells+b;
  float y=u->b0*x+u->z1[c];
  u->z1[c]=u->b1*x-u->a1*y+u->z2[c];
  u->z2[c]=u->b2*x-u->a2*y;x=y;
 }
 return x;
}
// TPT state variable filter, cutoff and damping ramped over each block.
static float lp1[2],lp2[2],g0,k0,fade,gd,kd,fd;
static void startFilter(void){
 float g=tanf(PI*frequency(ext[CUT])/F),k=1.55f-.014f*ext[RES];
 if(!g0){g0=g;k0=k;fade=1-ext[BYPASS];}
 gd=(g-g0)/N;kd=(k-k0)/N;fd=(1-ext[BYPASS]-fade)/N;
}
static inline void masterLP(float *s){
 g0+=gd;k0+=kd;fade+=fd;
 float inv=1/(1+g0*(g0+k0));
 for(int c=0;c<2;c++){
  float bp=(lp1[c]+g0*(s[c]-lp2[c]))*inv, low=lp2[c]+g0*bp;
  lp1[c]=2*bp-lp1[c];lp2[c]=2*low-lp2[c];s[c]+=fade*(low-s[c]);
 }
}
enum {OFF,ATTACK,DECAY,HOLD,RELEASE};
static int stage,gate;
static float progress,origin,env,stepA,stepD,stepR,sustain;
static void envelopeStart(void){
 if(playing!=gate){gate=playing;origin=env;stage=gate?ATTACK:RELEASE;progress=0;}
 stepA=1.f/(F*seconds(p[3][3]));stepD=1.f/(F*seconds(ext[DEC]));stepR=1.f/(F*seconds(p[3][4]));
 sustain=ext[SUS]*.01f;
}
// Quadratic curves also used by the on-screen graphs.
static inline void envelope(void){
 if(stage==OFF)return;
 if(stage==HOLD){env+=.001f*(sustain-env);return;}
 progress+=stage==ATTACK?stepA:stage==DECAY?stepD:stepR;
 float q=1-progress;q*=q;
 if(stage==ATTACK)env=1-(1-origin)*q;
 if(stage==DECAY)env=sustain+(1-sustain)*q;
 if(stage==RELEASE)env=origin*q;
 if(progress>=1){
  progress=0;
  if(stage==ATTACK){env=1;stage=DECAY;}
  else if(stage==DECAY){env=sustain;stage=HOLD;}
  else{env=0;stage=OFF;}
 }
}
// Sample peak hold 0.5 s; RMS of digitally rendered PCM, 150 ms time constant.
static float dbRms[2]={-90,-90},dbPeak[2]={-90,-90},power[2];
static int hold[2];
static void metering(const short *out){
 for(int c=0;c<2;c++){
  float sum=0,peak=0;
  for(int i=c;i<2*N;i+=2){float x=out[i]/32768.f;sum+=x*x;peak=fmaxf(peak,fabsf(x));}
  power[c]+=.06864f*(sum/N-power[c]);
  dbRms[c]=10*log10f(fmaxf(1e-9f,power[c]));
  float db=20*log10f(fmaxf(.0000316228f,peak));
  if(db>=dbPeak[c]){dbPeak[c]=db;hold[c]=F/2;}
  else if(hold[c]>0)hold[c]-=N;
  else dbPeak[c]=fmaxf(db,dbPeak[c]-24.f*N/F);
 }
}
