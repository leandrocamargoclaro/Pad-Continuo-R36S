#define main nativeMain
#include "../pad22/src/trio.c"
#undef main
#include <assert.h>
void snapshot(char *name){
 draw();FILE *f=fopen(name,"wb");fwrite(pix,1,sizeof pix,f);fclose(f);
}
static short ax[4];
short axis(void *j,int i){return ax[i];}
int main(){
 init();cal=12;
 na=4;JoystickGetAxis=axis;learning=0;ax[2]=31900;learnStick();ax[2]=0;learnStick();ax[3]=-31500;learnStick();ax[3]=0;learnStick();
 assert(stick[0]==2&&stick[2]==3&&stick[3]==-1&&learning==-1);
 moveAxis(0,-1,0.1);assert(ext[CUT]==77);
 moveAxis(0,.15,0.1);assert(ext[CUT]==77);
 moveAxis(1,1,0.1);assert(ext[RES]==20);
 short out[1024]={};
 for(int j=0;j<512;j++)out[2*j]=16384;
 for(int b=0;b<400;b++)metering(out);
 assert(fabs(dbPeak[0]+6.0206)<.01&&dbRms[1]<=-89&&fabs(dbRms[0]+6.0206)<.01);
 for(int b=0;b<7;b++)for(int d=-12;d<=12;d+=12){
  for(int i=0;i<7;i++)ext[i]=i==b?d:0;
  double in=0,sum=0;
  for(int i=0;i<48000;i++){
    if(!(i%512))equalizer();
    double x=sin(2*M_PI*i*hz[b]/48000.0);
    double a=toneEQ(x,0);if(i>32000){in+=x*x;sum+=a*a;}
  }
  double db=10*log10(sum/in);
  printf("%d Hz %+d dB -> %+.3f dB\n",hz[b],d,db);
  assert(fabs(db-d)<.08);
 }
 int example[]={-4,-2,1,2,3,1,-2};
 memcpy(ext,example,sizeof example);
 ext[CUT]=62;ext[RES]=42;
 action(4);action(10);action(11);
 for(int i=0;i<250;i++)audio(out);
 assert(stage==HOLD&&fabs(env-.82)<.001);
 snapshot("live.raw");action(5);snapshot("mixer.raw");action(5);
 for(int i=0;i<8;i++){
  assert(pg==i);
  row=i==5?4:0;
  char file[35];sprintf(file,"pg%d.raw",pg);snapshot(file);
  for(int k=0;k<sizes[i];k++){action(1);action(2);action(3);draw();}
  action(7);
 }
 pg=5;row=2;action(8);int a=ext[row];action(11);assert(ext[4]==0);action(9);assert(ext[2]==a);
 action(4);for(int i=0;i<250;i++)audio(out);
 assert(stage==OFF&&env==0);
 playing=1;
 for(int i=0;i<2000;i++){
  ext[CUT]=i%2?0:100;ext[RES]=100;
  for(int b=0;b<7;b++)ext[b]=i%300<150?-12:12;
  audio(out);
  assert(isfinite(lp1[0])&&isfinite(bells[6].z1[0])&&isfinite(dbPeak[0]));
 }
 puts("OK");return 0;
}
