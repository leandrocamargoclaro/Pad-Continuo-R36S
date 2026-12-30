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
#define F 48000
#define N 512
#define PI 3.14159265f
int p[5][6]={{0,65,1,64,15,0},{1,48,1,72,12,0},{2,28,2,62,8,0},{42,24,75,14,38,65},{0,0,0,0,3,1}};
int top[5][6]={{5,100,2,100,100,1},{5,100,2,100,100,1},{5,100,2,100,100,1},{100,100,100,100,100,100},{9,9,9,11,4,17}};
char *tone[]={"Veludo","Cordas","Coral","Vidro","Orgao","Analogico"};
char *sharp[]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
char *flat[]={"C","Db","D","Eb","E","F","Gb","G","Ab","A","Bb","B"};
char **note=flat;
int live=1;
char *mode[]={"Nota","Quinta","Maior","Menor","7","m7","maj7","m(maj7)","sus2","sus4","7sus4","add9","madd9","9","m9","maj9","dim","m7b5"};
char *suffix[]={"","5","","m","7","m7","maj7","m(maj7)","sus2","sus4","7sus4","add9","madd9","9","m9","maj9","dim","m7b5"};
int ch[18][6]={{1,0},{2,0,7},{3,0,4,7},{3,0,3,7},{4,0,4,7,10},{4,0,3,7,10},{4,0,4,7,11},{4,0,3,7,11},{3,0,2,7},{3,0,5,7},{4,0,5,7,10},{4,0,4,7,14},{4,0,3,7,14},{5,0,4,7,10,14},{5,0,3,7,10,14},{5,0,4,7,11,14},{3,0,3,6},{4,0,3,6,10}};
int playing,pg,row;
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
static Filter fil[3][2],eq[2];
static float ph[3][98][2],level[3][98],amp[3],env,wet,master,shine;
static float tail[4][4096],damp[4],ring[4096],up;
static int pos[4],ix;
float oct(int n){return ring[(ix-3072+n)&4095];}
void audio(short *out){
 float g[3],k[3],inv[3],inc[3][98],delta[3][98],gain[3],target[3];
 int *shape=ch[p[4][5]],count[3]={},list[3][98];
 float norm=1/sqrtf(shape[0]);
 for(int l=0;l<3;l++){
 g[l]=tanf(PI*cutoff(p[l][3])/F);k[l]=1.65f-.014f*p[l][4];inv[l]=1/(1+g[l]*(g[l]+k[l]));
 target[l]=p[l][5]?0:p[l][1]*.01f;
 gain[l]=exp2f(p[4][l]/6.0206f);
 float dest[98]={};
 int root=12*(p[4][4]+p[l][2])+p[4][3];
 for(int j=1;j<=shape[0];j++)dest[root+shape[j]]=norm;
 for(int m=0;m<98;m++){
 float *val=&level[l][m];
 if(!dest[m]&&*val<.00005f){*val=0;continue;}
 list[l][count[l]++]=m;
 inc[l][m]=2048.f*440/F*exp2f((m-69)/12.f);
 delta[l][m]=.14f*(dest[m]-*val)/N;
 }}
 float rate=5.f/(F*(.06f+.06f*p[3][playing?3:4])),fb=.5f+.00435f*p[3][2];
 for(int i=0;i<N;i++){
 env+=(playing-env)*rate;wet+=.001f*(p[3][0]*.01f-wet);shine+=.001f*(p[3][1]*.01f-shine);master+=.001f*(p[3][5]*.01f-master);
 float mix[2]={};
 for(int l=0;l<3;l++){
 amp[l]+=.001f*(target[l]-amp[l]);
 for(int c=0;c<2;c++){
 float x=0;
 for(int j=0;j<count[l];j++){int v=list[l][j];if(!c)level[l][v]+=delta[l][v];
 float *a=&ph[l][v][c];
 *a+=inc[l][v]*(1+(c?1:-1)*(.0011f+l*.0006f));if(*a>=2048)*a-=2048;
 int z=*a;float *w=table[p[l][0]];
 x+=level[l][v]*(w[z]+(*a-z)*(w[(z+1)&2047]-w[z]));}
 Filter *f=&fil[l][c];
 float b=(f->a+g[l]*(x-f->b))*inv[l],low=f->b+g[l]*b;
 f->a=2*b-f->a;f->b=2*low-f->b;
 mix[c]+=amp[l]*low;}
 }
 float scale=.31f*env;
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
 Filter *f=&eq[c];f->lo+=.0284f*(x-f->lo);f->hi+=.325f*(x-f->hi);
 x=(gain[0]*f->lo+gain[1]*(f->hi-f->lo)+gain[2]*(x-f->hi))*master;
 out[2*i+c]=30000*x/sqrtf(1+x*x);}
 }}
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
void draw(){
 U white=0xeaf2ff,muted=0xa2b5cb;
 box(0,0,640,480,0xb1422);
 txt(16,25,16,white,"PAD Continuo R36S");
 char s[100];sprintf(s,"%s%d  /  %s",note[p[4][3]],p[4][4],mode[p[4][5]]);
 txt(236,25,22,accent,live?"AO VIVO":s);txt(490,28,16,playing?accent:muted,playing?"TOCANDO":"EM PAUSA");
 if(cal<12){
 txt(24,115,22,accent,"CONFIGURAR CONTROLES");
 sprintf(s,"Passo %d de 12",cal+1);txt(24,169,22,muted,s);
 txt(24,224,34,white,keys[cal]);txt(24,302,22,white,"Pressione e solte o controle indicado.");
 txt(24,352,16,muted,"Use o direcional digital. Deixe os analogicos em repouso.");
 txt(24,400,16,accent,msg);return;}
 if(live){
 int m=p[4][5],r=p[4][3],o=p[4][4];
 box(24,74,592,106,0x1a2a3e);
 sprintf(s,"%s%s",note[r],suffix[m]);txt(40,83,34,accent,s);
 sprintf(s,"Base %s%d   /   %s",note[r],o,mode[m]);txt(40,139,16,white,s);
 txt(329,92,16,muted,"NOTAS DO ACORDE");
 s[0]=0;for(int j=1;j<=ch[m][0];j++){strcat(s,note[(r+ch[m][j])%12]);strcat(s,"  ");}
 txt(329,119,22,white,s);
 for(int l=0;l<3;l++){int x=24+200*l;
 txt(x,192,22,p[l][5]?muted:white,tone[p[l][0]]);
 box(x,231,185,6,0x30475a);box(x,231,p[l][5]?0:185*p[l][1]/100,6,accent);}
 txt(24,258,22,white,"Esq / Dir   Semitom       Baixo / Cima   Tom");
 txt(24,299,22,white,"L1 / R1   Acordes           X   Maior / menor");
 txt(24,340,22,white,"Y   Setimas      A   Tocar / parar      B   Editar");
 txt(24,393,16,muted,"SELECT   # / b          START   Salvar          Ambos   Sair");
 txt(24,434,16,accent,msg[0]?msg:"PAD Continuo R36S   /   2.0");
 return;}
 char *tabs[]={"Voz 1","Voz 2","Voz 3","Espaco","EQ / Tom"};
 for(int i=0;i<5;i++){box(24+i*119,72,115,37,i==pg?accent:0x1a2a3e);txt(39+119*i,80,16,i==pg?0xe1d29:white,tabs[i]);}
 char *names[][6]={{"Timbre","Volume","Oitava","Cutoff","Ressonancia","Silenciar"},{"Reverb","Shimmer","Cauda","Ataque","Soltura","Master"},{"Graves","Medios","Agudos","Nota","Oitava base","Harmonia"}};
 for(int i=0;i<6;i++){
 int y=121+44*i,v=p[pg][i],min=pg==4?(i<3?-9:i==4?2:0):0;
 if(i==row){box(24,y,590,41,0x203749);box(24,y,4,41,accent);}
 txt(40,y+6,22,white,names[pg<3?0:pg-2][i]);
 sprintf(s,"%d %%",v);
 if(pg<3){if(!i)strcpy(s,tone[v]);if(i==2)sprintf(s,"%+d",v-1);if(i==3)sprintf(s,"%.0f Hz",cutoff(v));if(i==5)strcpy(s,v?"Sim":"Nao");}
 if(pg==3&&(i==3||i==4))sprintf(s,"%.2f s",.06+.06*v);
 if(pg==4){if(i<3)sprintf(s,"%+d dB",v);if(i==3)strcpy(s,note[v]);if(i==4)sprintf(s,"%d",v);if(i==5)strcpy(s,mode[v]);}
 box(252,y+18,175,5,0x3c5065);box(252,y+18,175*(v-min)/(top[pg][i]-min),5,i==row?accent:0x7eadd3);
 txt(447,y+6,22,i==row?accent:white,s);}
 txt(24,398,16,white,"L1 / R1  Pagina      A  Tocar / parar      B  Ao vivo");
 txt(24,426,16,muted,"START  Salvar      SELECT  Carregar      Ambos  Sair");
 txt(24,452,16,accent,msg);}
int save(char *path,void *data,size_t size){
 FILE *f=fopen("novo.tmp","wb");if(!f)return 0;
 int ok=fwrite(data,1,size,f)==size;return !fclose(f)&&ok&&!rename("novo.tmp",path);}
int readfile(char *path,void *data,size_t size){
 FILE *f=fopen(path,"rb");if(!f)return 0;int ok=fread(data,1,size,f)==size;fclose(f);return ok;}
int load(){
 int t[5][6];if(!readfile("pad.dat",t,sizeof t))return 0;
 for(int i=0;i<5;i++)for(int j=0;j<6;j++)if(t[i][j]>top[i][j]||t[i][j]<(i==4?(j<3?-9:j==4?2:0):0))return 0;
 memcpy(p,t,sizeof p);return 1;}
void action(int n){
 msg[0]=0;
 int *m=&p[4][5];
 if(n==5){live=!live;return;}
 if(live&&n<4){
 int d[]={2,-2,-1,1};int pitch=p[4][4]*12+p[4][3]+d[n];
 if(pitch<24||pitch>59){strcpy(msg,"Limite da fundamental: C2 a B4");return;}
 p[4][3]=pitch%12;p[4][4]=pitch/12;return;}
 if(live&&(n==6||n==7)){*m=(*m+(n==6?17:1))%18;return;}
 if(live&&n==9){note=note==sharp?flat:sharp;strcpy(msg,note==flat?"Bemois (b)":"Sustenidos (#)");return;}
 if(n==10){int flip[]={2,2,3,2,5,4,7,6,2,2,2,12,11,14,13,14,3,5};*m=flip[*m];return;}
 if(n==11){int seven[]={4,4,4,5,6,7,2,3,10,10,9,4,5,4,5,6,17,16};*m=seven[*m];return;}
 if(n<2)row=(row+(n?1:5))%6;
 else if(n<4){int *v=&p[pg][row],min=pg==4?(row<3?-9:row==4?2:0):0;
 *v+=n==3?1:-1;if(*v<min)*v=min;if(*v>top[pg][row])*v=top[pg][row];}
 else if(n==4)playing=!playing;

 else if(n<8)pg=(pg+(n==7?1:4))%5;
 else if(n==8)strcpy(msg,save("pad.dat",p,sizeof p)?"Ajustes salvos":"Erro ao salvar");
 else strcpy(msg,load()?"Ajustes recuperados":"Sem ajustes salvos");}
void *joy;int nb,nh,na,base[16];
int down(int n){
 if(n<64)return n<nb&&JoystickGetButton(joy,n);
 if(n<80)return (n-64)/4<nh&&(JoystickGetHat(joy,(n-64)/4)&(1<<(n%4)));
 int i=(n-80)/2;return i<na&&(JoystickGetAxis(joy,i)-base[i])*(n%2?1:-1)>22000;}
void input(){
 static int old[12];static U repeat[4];
 if(cal<12){
 int k=0;while(k<112&&!down(k))k++;
 if(k==112){waitRelease=0;return;}
 if(waitRelease)return;
 waitRelease=1;
 for(int j=0;j<cal;j++)if(map[j]==k){strcpy(msg,"Ja utilizado. Solte e tente novamente.");return;}
 map[cal++]=k;msg[0]=0;
 if(cal==12&&!save("botoes.dat",map,sizeof map))strcpy(msg,"Falha ao salvar botoes");
 return;}
 if(waitRelease){if(!down(map[11]))waitRelease=0;return;}
 if(down(map[8])&&down(map[9])){quit=1;return;}
 for(int j=0;j<12;j++){
 int b=down(map[j]);U now=GetTicks();
 if(j==8||j==9){if(!b&&old[j])action(j);}
 else if(b&&(!old[j]||(!live&&j<4&&now>=repeat[j]))){action(j);if(j<4)repeat[j]=now+(old[j]?55:390);}
 old[j]=b;}}
int main(int argc,char **argv){
 setbuf(stdout,NULL);init();load();short buf[2*N];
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
 if(test)cal=12;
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
