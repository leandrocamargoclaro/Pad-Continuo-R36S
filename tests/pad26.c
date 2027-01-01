// Run only inside a temporary directory. All fixtures are local and disposable.
#ifdef NDEBUG
#undef NDEBUG
#endif
#define main padMain
#include "../pad26/src/trio.c"
#undef main
#include <assert.h>
#include <sys/stat.h>

static void shot(const char *name){
 draw();FILE *f=fopen(name,"wb");assert(f&&fwrite(pix,1,sizeof pix,f)==sizeof pix);fclose(f);
}
static void writeText(const char *name,const char *text){
 FILE *f=fopen(name,"w");assert(f);fputs(text,f);fclose(f);
}
static int sdlPower(int *timeLeft,int *pct){(void)timeLeft;*pct=37;return 3;}
static void telemetry(void){
 assert(powerReading("missing")==-1);
 powerInfo=sdlPower;assert(powerReading("missing")==37+CHARGING);powerInfo=NULL;
 mkdir("supply",0700);mkdir("supply/ctrl",0700);mkdir("supply/usb",0700);mkdir("supply/rk817-battery",0700);
 writeText("supply/ctrl/type","Battery");writeText("supply/ctrl/scope","Device");writeText("supply/ctrl/capacity","100");
 writeText("supply/usb/type","USB");writeText("supply/usb/capacity","90");
 assert(readBattery("supply")==-1);
 writeText("supply/rk817-battery/type","Battery\n");
 writeText("supply/rk817-battery/capacity","0");assert(readBattery("supply")==0);
 writeText("supply/rk817-battery/capacity","100");assert(readBattery("supply")==100);
 writeText("supply/rk817-battery/capacity","72\n");writeText("supply/rk817-battery/status","Charging");
 assert(readBattery("supply")==72+CHARGING);
 writeText("supply/rk817-battery/status","Discharging");assert(readBattery("supply")==72);
 writeText("supply/rk817-battery/capacity","101");assert(readBattery("supply")==-1);
 writeText("supply/rk817-battery/capacity","73?");assert(readBattery("supply")==-1);
 writeText("supply/rk817-battery/charge_now","1357");writeText("supply/rk817-battery/charge_full","2000");
 assert(readBattery("supply")==68);
 writeText("supply/rk817-battery/present","0");assert(readBattery("supply")==-1);
 CpuTime a,b;assert(cpuParse("cpu  10 0 5 80 5 0 0 0",&a));
 assert(cpuParse("cpu  20 0 15 160 5 0 0 0",&b));assert(cpuDelta(a,b)==20);
}
static void effects(void){
 for(int track=0;track<3;track++){
  // Inactive voices, including tracks with effects enabled, cannot pick up
  // another track's input. Each echo is tested at a different tap distance.
  for(int effect=0;effect<2;effect++){
   memset(inserts,0,sizeof inserts);
   for(int i=0;i<3;i++)goals[i]=(FXTarget){effect?0:1,.8f,effect?1:0,.35f,1,(i+1)*4800};
   int first=-1;double tailEnergy=0;
   for(int i=-8000;i<49000;i++){
    for(int l=0;l<3;l++){
     float input[2]={i==0&&track==l,0},out[2]={0};
     insertStep(l,input,out);
     assert(isfinite(out[0])&&isfinite(out[1]));
     if(track!=l)assert(!out[0]&&!out[1]);
     if(i>0&&(out[0]||out[1])){
      if(first==-1)first=i;
      if(i>first)tailEnergy+=out[0]*out[0]+out[1]*out[1];
     }
    }
   }
   assert(first==(effect?(track+1)*4800:1429));assert(tailEnergy>.0001);
  }
 }
 memset(inserts,0,sizeof inserts);
}
static void recall(void){
 Patch old;memcpy(old.params,p,sizeof p);memcpy(old.extra,ext,sizeof ext);
 old.extra[FADE_TIME]=70;old.extra[OVERLAP]=17;old.params[0][1]=57;
 for(int n=0;n<3;n++){
  size_t size=sizeof p+sizeof(int)*(n==0?0:n==1?12:14);
  assert(save("pad.dat",&old,size));assert(load());
  assert(p[0][1]==57&&ext[FADE_TIME]==(n==2?70:20)&&ext[OVERLAP]==(n==2?17:100));
  for(int l=0;l<3;l++)assert(ext[FXBASE(l)+ECHO]==0&&ext[FXBASE(l)+ROOM]==0);
 }
 old.extra[FXBASE(0)+TIME]=0;
 assert(save("pad.dat",&old,sizeof old));assert(!load());
 assert(save("pad.dat",&old,sizeof old-1));assert(!load());
 remove("pad.dat");p[0][1]=65;ext[FADE_TIME]=20;ext[OVERLAP]=100;
}
int main(int argc,char **argv){
 (void)argv;init();cal=12;
 if(argc>1){
  samples();openBank();assert(bankMask==0x03ffffffu&&bankReady());
  for(int i=0;i<16;i++){
   presetBank(i<14?i+3:i-14);
   assert(p[0][0]==(i<14?i+8:7));
   playing=1;ext[FXBASE(0)+ROOM]=66;ext[FXBASE(0)+ECHO]=43;short out[N*2];
   for(int j=0;j<65;j++)audio(out);
   assert(dbPeak[0]>-80&&isfinite(dbPeak[1]));
  }
  puts("26 WAVs OK");return 0;
 }
 telemetry();effects();recall();
 short out[2*N];stick[0]=2;stick[2]=3;
 action(PAD_A);for(int i=0;i<215;i++)audio(out);
 assert(stage==HOLD);assert(dbPeak[0]>-50&&dbPeak[1]>-50);
 cpuLoad=18;battery=72;shot("inicio.raw");
 battery=CHARGING+100;cpuLoad=100;p[3][5]=100;shot("carga.raw");
 battery=12;shot("baixa.raw");battery=-1;cpuLoad=-1;shot("sem-dados.raw");p[3][5]=65;
 action(PAD_RIGHT);assert(p[4][3]==1);action(PAD_LEFT);assert(!p[4][3]);
 for(int i=0;i<18;i++){action(PAD_UP);assert(p[4][5]==(i+2)%18);}
 action(PAD_L1);action(PAD_L1);action(PAD_R1);assert(p[4][5]==5);
 action(PAD_B);assert(mixer);
 for(int i=0;i<5;i++){
  for(int l=0;l<3;l++){
   int *v=control(mixControl(l,i)),n=*v;
   action(PAD_RIGHT);assert(*v==n+1);action(PAD_LEFT);assert(*v==n);
   action(PAD_DOWN);
  }
  action(PAD_R1);
 }
 action(PAD_B);assert(!live&&!mixer&&pg==0);
 for(int l=0;l<3;l++){
  assert(pg==l);action(PAD_X);assert(row==6);
  for(int i=0;i<5;i++){
   int *v=ext+FXBASE(l)+i,n=*v;
   action(PAD_RIGHT);assert(*v==n+1);
   action(PAD_LEFT);assert(*v==n);
   int k=FXBASE(l)+i;
   adjust(31+k,-999);assert(*v==lo(k));adjust(31+k,999);assert(*v==hi(k));
   int test[]={23+l*11,55+l*6,12+l*8,25+l*10,25+l*4};
   *v=test[i];action(PAD_DOWN);
  }
  assert(row==0);action(PAD_R1);
 }
 pg=1;row=8;shot("pistas.raw");
 for(int i=0;i<10;i++){pg=i;for(int j=0;j<sizes[i];j++){row=j;draw();}}
 pg=0;row=0;
 action(PAD_B);action(PAD_B);param=4;sel=1;shot("mixer.raw");
 action(PAD_Y);assert(solo==1);action(PAD_Y);assert(solo==-1);action(PAD_B);
 action(PAD_START);int saved[EXTRAS];memcpy(saved,ext,sizeof saved);
 memset(ext,0,sizeof ext);action(PAD_SELECT);assert(!memcmp(ext,saved,sizeof ext));
 for(int i=0;i<3;i++){
  ext[FXBASE(i)+ECHO]=ext[FXBASE(i)+ROOM]=ext[FXBASE(i)+TAIL]=100;
  ext[FXBASE(i)+FEEDBACK]=80;
 }
 for(int i=0;i<1250;i++){
  for(int l=0;l<3;l++)ext[FXBASE(l)+TIME]=i%96+5;
  if(i%16==0){p[4][5]=(i/16)%18;p[4][3]=(i/16)%12;}
  if(i%63==0)solo=(solo+2)%4-1;
  audio(out);
  for(int n=0;n<2*N;n++)assert(abs(out[n])<=30000);
  assert(isfinite(lp1[0])&&isfinite(bells[6].z1[0])&&isfinite(dbPeak[0]));
 }
 playing=0;for(int i=0;i<3000;i++)audio(out);
 assert(stage==OFF&&dbPeak[0]<-60&&dbPeak[1]<-60);
 puts("PAD 2.6 OK");
}
