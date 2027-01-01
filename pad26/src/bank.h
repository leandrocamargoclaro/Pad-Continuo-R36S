// Voice 7 has independent samples for each pitch class. 8..21 use single
// recordings in D (8..18) or B minor (19..21), shared across three layers.
#define BANK_TONE 7
#define BANK_LEN (44100*36)
#define BANK_ALL 4095u
#define BANK_FILES 26
static unsigned bankMask;
static short *bankData[BANK_FILES];
static int bankReady(void){return (bankMask&BANK_ALL)==BANK_ALL;}
static int activeBank(void){return p[0][0]>=7||p[1][0]>=7||p[2][0]>=7;}
static int padRoot(int t){return t>=19?11:2;}
static int offset(int key,int t){return (key%12+18-padRoot(t))%12-6;}
static int toneAvailable(int l,int t){
 if(t<0||t>21)return 0;
 if(t<=5)return 1;
 if(t==7)return bankReady();
 if(t>=8)return !!(bankMask&(1u<<(12+t-8)));
#ifdef WEB
 (void)l;return 0;
#else
 return loops[l].data!=NULL;
#endif
}
static void activateBank(void){
 for(int l=0;l<3;l++){
  int t=21;while(t>5&&!toneAvailable(l,t))t--;
  top[l][0]=t;
 }
}
#ifdef WEB
// Reserve all buffers without changing the linear memory during playback.
static short webData[BANK_FILES][BANK_LEN*2];
int reserveNote(int n){
 if(n<0||n>=BANK_FILES)return 0;
 bankData[n]=webData[n];return (int)webData[n];
}
void noteReady(int n){
 if(n>=0&&n<BANK_FILES&&bankData[n])bankMask|=1u<<n;
 activateBank();
}
#else
static void openBank(void){
 const char *files[]={"00_C","01_Cs","02_D","03_Ds","04_E","05_F","06_Fs","07_G","08_Gs","09_A","10_As","11_B"};
 for(int n=0;n<BANK_FILES;n++){
  char name[80];if(n>=12)snprintf(name,sizeof name,"pads/%02d.wav",n-12);else snprintf(name,sizeof name,"ennui/%s.wav",files[n]);
  FILE *f=fopen(name,"rb");Loop item={0};
  if(f&&wav(f,&item)&&item.rate==44100&&item.channels==2&&item.frames==BANK_LEN){
   bankData[n]=item.data;bankMask|=1u<<n;
  }else{free(item.data);printf("Biblioteca: verifique %s\n",name);}
  if(f)fclose(f);
 }
 activateBank();
 printf("Bibliotecas: %08x\n",bankMask);
}
static const char *timbres[]={"01 Pads", "02 Atmospheric", "03 Cinematic", "04 Evolving", "05 Simple", "06 Shimmer", "07 Guitar", "07 Ambient", "08 Wondrous", "09 Celestial", "10 Luminous", "Minor 1", "Minor 2 Gregorian", "Minor 3 Shadow", "Worship Pad (Ennui)", "Ennui + Cordas + Coral", "Trio sintetizado"};
static int group(int k){return k<11?0:k<14?1:k<16?2:3;}
static int groupFirst[]={0,11,14,16,17};
static int currentRow(void){
 int t=p[0][0];
 return t>=8?t-8:t==7?14+(!p[1][5]||!p[2][5]):16;
}
static void presetBank(int kind){
 if(kind<0||kind>16||(kind>=3&&!toneAvailable(0,kind+5))||(kind<2&&!bankReady()))return;
 const int patches[3][3][6]={
  {{7,88,1,100,8,0},{1,28,1,66,10,1},{2,18,2,62,8,1}},
  {{7,82,1,100,8,0},{1,24,1,66,10,0},{2,16,2,62,8,0}},
  {{0,65,1,64,15,0},{1,48,1,72,12,0},{2,28,2,62,8,0}}
 };
 for(int i=0;i<3;i++)for(int j=0;j<6;j++)p[i][j]=patches[kind>=3?0:kind][i][j];
 p[4][4]=3;p[4][5]=kind==2?1:0;
 if(kind>=3){p[0][0]=kind+5;p[4][3]=padRoot(p[0][0]);}
}
#endif
static inline float bankSample(int toneId,int key,int c,float step,double *phase){
 short *pcm=bankData[toneId==7?key%12:12+toneId-8];if(!pcm)return 0;
 double t=*phase;int i=(int)t, j=(i+1==BANK_LEN?0:i+1);
 float frac=(float)(t-i),a=pcm[i*2+c],b=pcm[j*2+c];
 if(c){t+=step;if(t>=BANK_LEN)t-=BANK_LEN;*phase=t;}
 return (a+(b-a)*frac)*(2.15f/32768.f);
}
