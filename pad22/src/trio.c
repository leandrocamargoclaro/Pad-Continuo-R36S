#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <dlfcn.h>
#include "font.h"
typedef uint32_t U;
typedef struct{int freq; unsigned short format; unsigned char channels,silence;unsigned short samples,padding;U size;void *callback,*userdata;} Spec;
#define SDL(X) X(int,Init,(U)) X(char*,GetError,(void)) X(void*,CreateWindow,(char*,int,int,int,int,U)) X(void*,CreateRenderer,(void*,int,U)) X(int,RenderSetLogicalSize,(void*,int,int)) X(void*,CreateTexture,(void*,U,int,int,int)) X(int,UpdateTexture,(void*,void*,void*,int)) X(int,RenderClear,(void*)) X(int,RenderCopy,(void*,void*,void*,void*)) X(void,RenderPresent,(void*)) X(int,PollEvent,(void*)) X(int,NumJoysticks,(void)) X(void*,JoystickOpen,(int)) X(int,JoystickNumButtons,(void*)) X(int,JoystickNumHats,(void*)) X(int,JoystickNumAxes,(void*)) X(unsigned char,JoystickGetButton,(void*,int)) X(unsigned char,JoystickGetHat,(void*,int)) X(short,JoystickGetAxis,(void*,int)) X(U,OpenAudioDevice,(void*,int,Spec*,Spec*,int)) X(void,PauseAudioDevice,(U,int)) X(U,GetQueuedAudioSize,(U)) X(int,QueueAudio,(U,void*,U)) X(void,Delay,(U)) X(U,GetTicks,(void)) X(void,Quit,(void)) X(int,ShowCursor,(int))
#define DECL(t,n,a) static t (*n)a;
SDL(DECL)
#define LOAD(t,n,a) if(!(n=dlsym(lib,"SDL_"#n))){puts("Falta SDL_"#n);return 2;}
#include "engine.h"
U pix[480][640],accent=0x65ebcb;
void box(int x,int y,int w,int h,U col){for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)if((U)i<640&&(U)j<480)pix[j][i]=col;}
void txt(int x,int y,int s,U col,char *str){
 for(;*str;str++){
 int z=*str-32;if((U)z>=96)continue;
 const unsigned char *v=s==16?f16[z]:s==22?f22[z]:f34[z];
 for(int j=0;j<s+8;j++)for(int i=0;i<s;i++){
 U a=v[1+j*s+i];if(!a||(U)(x+i)>=640||(U)(y+j)>=480)continue;
 U *pt=&pix[y+j][x+i],m=0xff00ff,n=0xff00;
 *pt=((((col&m)*a+(*pt&m)*(256-a))>>8)&m)|((((col&n)*a+(*pt&n)*(256-a))>>8)&n);}
 x+=v[0];}}
char *keys[]={"CIMA","BAIXO","ESQUERDA","DIREITA","A","B","L1","R1","START","SELECT","X","Y"};
int map[12],cal,waitRelease,quit;
char msg[100]="";
#include "panel.h"
int save(char *path,void *data,size_t size){
 FILE *f=fopen("novo.tmp","wb");if(!f)return 0;
 int ok=fwrite(data,1,size,f)==size;return !fclose(f)&&ok&&!rename("novo.tmp",path);}
int readfile(char *path,void *data,size_t size){
 FILE *f=fopen(path,"rb");if(!f)return 0;int ok=fread(data,1,size,f)==size;fclose(f);return ok;}
typedef struct {int params[5][6],extra[EXTRAS];} Patch;
int storePatch(void){
 Patch preset;
 memcpy(preset.params,p,sizeof p);memcpy(preset.extra,ext,sizeof ext);
 return save("pad.dat",&preset,sizeof preset);
}
int load(void){
 Patch preset;
 int legacy=!readfile("pad.dat",&preset,sizeof preset);
 if(legacy){
  if(!readfile("pad.dat",preset.params,sizeof p))return 0;
  int *a=preset.params[4];
  int migration[]={a[0],a[0],a[1],a[1],a[1],a[2],a[2],83,14,11,100,1};
  memcpy(preset.extra,migration,sizeof migration);
 }
 for(int i=0;i<EXTRAS;i++)if(preset.extra[i]<lo(i)||preset.extra[i]>hi(i))return 0;
 for(int i=0;i<5;i++)for(int j=0;j<6;j++){
  int *t=preset.params[i];
  if(i<3&&j==0&&t[j]==6&&!loops[i].data){t[j]=i;t[5]=1;}
  if(t[j]>top[i][j]||t[j]<(i==4?(j<3?-9:j==4?2:0):0))return 0;
 }
 memcpy(p,preset.params,sizeof p);memcpy(ext,preset.extra,sizeof ext);
 return 1;
}
void action(int n){
 msg[0]=0;
 int *m=&p[4][5];
 if(n==5){
 if(mixer){mixer=0;live=0;pg=sel;row=0;}
 else if(live){mixer=1;live=0;}
 else live=1;
 return;}
 if(mixer){
 if(n==9){mixer=0;live=1;return;}
 if(n==10){solo=-1;p[sel][5]^=1;return;}
 if(n==11){solo=solo==sel?-1:sel;return;}
 if(n==6||n==7){param=(param+(n==7?1:2))%3;return;}
 if(n<2){sel=(sel+(n?1:2))%3;return;}
 if(n<4){int *v=&p[sel][par[param]];*v+=n==3?1:-1;if(*v<0)*v=0;if(*v>100)*v=100;return;}
 }
 if(live&&n<4){
 int d[]={2,-2,-1,1};int pitch=p[4][4]*12+p[4][3]+d[n];
 if(pitch<24||pitch>59){strcpy(msg,"Limite da fundamental: C2 a B4");return;}
 p[4][3]=pitch%12;p[4][4]=pitch/12;return;}
 if(live&&(n==6||n==7)){*m=(*m+(n==6?17:1))%18;return;}
 if(live&&n==9){note=note==sharp?flat:sharp;strcpy(msg,note==flat?"Bemois (b)":"Sustenidos (#)");return;}
 if(!live&&!mixer&&pg==5&&(n==10||n==11)){
  if(n==10)ext[row]=0;else memset(ext,0,7*sizeof(int));return;
 }
 if(!live&&!mixer&&pg==6&&(n==10||n==11)){
  if(n==10)ext[BYPASS]^=1;else learning=0;return;
 }
 if(n==10){int flip[]={2,2,3,2,5,4,7,6,2,2,2,12,11,14,13,14,3,5};*m=flip[*m];return;}
 if(n==11){int seven[]={4,4,4,5,6,7,2,3,10,10,9,4,5,4,5,6,17,16};*m=seven[*m];return;}
 if(n<2)row=(row+(n?1:sizes[pg]-1))%sizes[pg];
 else if(n<4)adjust(fields[pg][row],n==3?1:-1);
 else if(n==4)playing=!playing;
 else if(n<8){pg=(pg+(n==7?1:7))%8;row=0;}
 else if(n==8)strcpy(msg,storePatch()?"Ajustes salvos":"Erro ao salvar");
 else {solo=-1;strcpy(msg,load()?"Ajustes recuperados":"Sem ajustes salvos");}}
void *joy;int nb,nh,na,base[16];
int down(int n){
 if(n<64)return n<nb&&JoystickGetButton(joy,n);
 if(n<80)return (n-64)/4<nh&&(JoystickGetHat(joy,(n-64)/4)&(1<<(n%4)));
 int i=(n-80)/2;return i<na&&(JoystickGetAxis(joy,i)-base[i])*(n%2?1:-1)>22000;}
static int axisUsed(int i){
 for(int k=0;k<12;k++)if(map[k]>=80&&(map[k]-80)/2==i)return 1;
 return 0;
}
static int validStick(void){
 for(int j=0;j<=2;j+=2)
 if(stick[j]<0||stick[j]>=na||axisUsed(stick[j])||(stick[j+1]!=1&&stick[j+1]!=-1))return 0;
 return stick[0]!=stick[2];
}
static void learnStick(void){
 if(down(map[5])){
  stick[0]=stick[2]=-1;learning=-1;strcpy(msg,"Joystick desativado. Use a pagina XY.");
 }else if(learning%2){
  int i=stick[learning-1];
  if(abs(JoystickGetAxis(joy,i)-base[i])<6500)learning++;
  if(learning==4){learning=-1;strcpy(msg,"Joystick configurado");}
 }else{
  int best=18000,idx=-1,sign=1;
  for(int i=0;i<na;i++){
   if(axisUsed(i)||(learning==2&&i==stick[0]))continue;
   int v=JoystickGetAxis(joy,i)-base[i];
   if(abs(v)>best){best=abs(v);idx=i;sign=v>0?1:-1;}
  }
  if(idx>=0){stick[learning]=idx;stick[learning+1]=sign;learning++;}
 }
 if(learning<0&&!save("analog.dat",stick,sizeof stick))strcpy(msg,"Erro ao salvar joystick");
}
static float rem[2];
static void moveAxis(int j,float d,float dt){
 float f=(fabsf(d)-.2f)/.8f;
 if(f<=0){rem[j]=0;return;}
 if(f>1)f=1;
 rem[j]+=copysignf((5.f+62.f*f*f)*dt,d);
 int step=(int)rem[j];
 if(step){adjust(31+CUT+j,step);rem[j]-=step;}
}
static void joystick(void){
 static U last;
 U now=GetTicks();float dt=last?fminf(.05f,.001f*(now-last)):0;last=now;
 if(stick[0]<0)return;
 for(int j=0;j<2;j++){
  int i=stick[j*2];
  float v=(JoystickGetAxis(joy,i)-base[i])*stick[j*2+1]/32767.f;
  moveAxis(j,v,dt);
 }
}
void input(){
 static int old[12];static U repeat[4];
 if(cal<12){
 int k=0;while(k<112&&!down(k))k++;
 if(k==112){waitRelease=0;return;}
 if(waitRelease)return;
 waitRelease=1;
 for(int j=0;j<cal;j++)if(map[j]==k){strcpy(msg,"Ja utilizado. Solte e tente novamente.");return;}
 map[cal++]=k;msg[0]=0;
 if(cal==12){
 learning=0;
 if(!save("botoes.dat",map,sizeof map))strcpy(msg,"Falha ao salvar botoes");
 }
 return;}
 if(waitRelease){if(!down(map[11])&&!down(map[5])&&!down(map[10]))waitRelease=0;return;}
 if(down(map[8])&&down(map[9])){quit=1;return;}
 if(learning>=0){
 learnStick();memset(old,0,sizeof old);if(learning<0)waitRelease=1;return;
 }
 joystick();
 for(int j=0;j<12;j++){
 int b=down(map[j]);U now=GetTicks();
 if(j==8||j==9){if(!b&&old[j])action(j);}
 else if(b&&(!old[j]||(!live&&j<4&&now>=repeat[j]))){action(j);if(j<4)repeat[j]=now+(old[j]?55:390);}
 old[j]=b;}}
int main(int argc,char **argv){
 setbuf(stdout,NULL);init();samples();if(!load()){
 int any=0;
 for(int l=0;l<3;l++)if(loops[l].data){any=1;p[l][0]=6;p[l][2]=1;}
 if(any){for(int l=0;l<3;l++)p[l][5]=!loops[l].data;p[4][5]=0;p[4][3]=rootMidi%12;p[4][4]=rootMidi/12-1;}
 }short buf[2*N];
 if(argc>1&&!strcmp(argv[1],"test")){
 cal=12;playing=1;action(10);action(11);draw();FILE *f=fopen("tela.raw","wb");fwrite(pix,1,sizeof pix,f);fclose(f);
 f=fopen("som.raw","wb");for(int j=0;j<1400;j++){if(j==120)action(3);if(j==200)action(0);if(j==300)action(10);if(j==400)action(7);if(j==550)playing=0;audio(buf);fwrite(buf,1,sizeof buf,f);}fclose(f);
 live=0;action(8);int a=p[1][1];p[1][1]=0;action(9);if(p[1][1]!=a)return 9;
 for(int j=0;j<900;j++){for(int l=0;l<5;l++)for(int m=0;m<6;m++)p[l][m]=top[l][m];playing=1;audio(buf);}return 0;}
 void *lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);if(!lib){puts(dlerror());return 1;}SDL(LOAD)
 if(Init(0x230))goto err;
 void *win=CreateWindow("PAD Continuo R36S",0,0,640,480,0x1001);if(!win)goto err;
 ShowCursor(0);void *ren=CreateRenderer(win,-1,0);if(!ren)goto err;
 RenderSetLogicalSize(ren,640,480);void *tex=CreateTexture(ren,0x16362004,1,640,480);if(!tex)goto err;
 Spec fmt={F,0x8010,2,0,N};U dev=OpenAudioDevice(NULL,0,&fmt,NULL,0);if(!dev)goto err;
 int test=argc>1;
 for(int i=0;i<NumJoysticks();i++){void *j=JoystickOpen(i);if(j&&JoystickNumButtons(j)>nb){joy=j;nb=JoystickNumButtons(j);}}
 if(!joy&&!test){puts("Controle nao detectado");Quit();return 3;}
 if(joy){nh=JoystickNumHats(joy);na=JoystickNumAxes(joy);if(na>16)na=16;
 printf("Botoes %d hats %d eixos %d\n",nb,nh,na);
 Delay(200);U ev[32];while(PollEvent(ev)){}for(int i=0;i<na;i++)base[i]=JoystickGetAxis(joy,i);}
 if(readfile("botoes.dat",map,sizeof map)){cal=12;for(int j=0;j<12;j++)if(map[j]<0||map[j]>=112)cal=0;}
 if(cal==12){
  if(!readfile("analog.dat",stick,sizeof stick)){learning=0;stick[0]=-1;}
  else if(!validStick()){if(stick[0]!=-1)learning=0;stick[0]=-1;}
 }
 if(test){cal=12;learning=-1;}
 U next=0;int started=0;
 while(!quit){
 U ev[32];while(PollEvent(ev))if(ev[0]==256)quit=1;
 if(!test)input();
 while(GetQueuedAudioSize(dev)<5*sizeof buf){audio(buf);if(QueueAudio(dev,buf,sizeof buf))goto err;}
 if(!started){PauseAudioDevice(dev,0);started=1;}
 if(GetTicks()>=next){draw();if(UpdateTexture(tex,NULL,pix,640*4))goto err;RenderClear(ren);RenderCopy(ren,tex,NULL,NULL);RenderPresent(ren);next=GetTicks()+33;}
 Delay(4);if(test&&GetTicks()>800)quit=1;}
 Quit();puts("Fim");return 0;
 err:puts(GetError());Quit();return 1;}
