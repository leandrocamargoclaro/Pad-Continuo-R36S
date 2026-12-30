static const U snow=0xeaf2ff,gray=0x9db3c7,bg=0x0b1422,tile=0x152536,edge=0x2b4156,amber=0xffc875;
static int stick[4]={-1,1,-1,1},learning=-1;
static int sizes[]={6,6,6,4,4,7,3,3};
static int fields[][7]={
 {0,1,2,3,4,5},{6,7,8,9,10,11},{12,13,14,15,16,17},{18,19,20,23},
 {21,31+DEC,31+SUS,22},{31,32,33,34,35,36,37},{31+CUT,31+RES,31+BYPASS},{27,28,29}
};
static int *control(int i){return i>=31?&ext[i-31]:&p[i/6][i%6];}
static int minval(int i){return i>=31?lo(i-31):i==28?2:0;}
static int maxval(int i){return i>=31?hi(i-31):top[i/6][i%6];}
static void adjust(int i,int d){
 int *v=control(i);*v+=d;if(*v<minval(i))*v=minval(i);if(*v>maxval(i))*v=maxval(i);
 if(i==31+CUT||i==31+RES)ext[BYPASS]=0;
}
static void line(int x,int y,int a,int b,U col){
 int n=abs(a-x)+abs(b-y)+1;
 for(int i=0;i<=n;i++)box(x+i*(a-x)/n,y+i*(b-y)/n,2,2,col);
}
static void meter(void){
 char s[64];
 for(int c=0;c<2;c++){
  int y=47+c*20;
  txt(20,y-5,16,gray,c?"R":"L");
  for(int j=0;j<60;j++){
   U color=j<48?accent:j<54?amber:0xff736a;
   box(43+7*j,y,5,11,j<60+dbRms[c]?color:edge);
  }
  if(dbPeak[c]>=-60)box(43+(int)((dbPeak[c]+60)*6.96),y-1,3,13,snow);
  if(dbPeak[c]<=-89)strcpy(s,"--.-");else sprintf(s,"%.1f",dbPeak[c]);
  txt(477,y-5,16,dbPeak[c]>-6?amber:snow,s);
 }
 txt(550,40,16,gray,"PICO");txt(550,61,16,gray,"dBFS");
}
static void filterLabel(int x,int y){
 char s[78];sprintf(s,"Filtro geral    %.0f Hz      Res  %d %%     %s",frequency(ext[CUT]),ext[RES],ext[BYPASS]?"Bypass":stick[0]<0?"Manual":"Joystick");
 txt(x,y,16,ext[BYPASS]?gray:accent,s);
}
static void axes(int x,int y,int w,int h){
 box(x,y,w+1,h+1,tile);
 for(int i=0;i<=4;i++){box(x+w*i/4,y,1,h,edge);box(x,y+h*i/4,w,1,edge);}
}
static void adsrPanel(void){
 int x[5]={32,0,0,0,605};
 float a=seconds(p[3][3]),d=seconds(ext[DEC]),r=seconds(p[3][4]);
 float total=a+d+r+1;
 x[1]=32+(int)(573*a/total);x[2]=32+(int)(573*(a+d)/total);x[3]=32+(int)(573*(a+d+1)/total);
 int y[5]={251,150,251-ext[SUS],251-ext[SUS],251};
 axes(32,150,573,101);
 for(int i=0;i<4;i++){
  U col=i==row?amber:accent;
  for(int j=x[i];j<x[i+1];j++){
   float f=(float)(x[i+1]-j)/(x[i+1]-x[i]);
   int v=y[i+1]+(int)((y[i]-y[i+1])*f*f);
   float u=(float)(x[i+1]-j-1)/(x[i+1]-x[i]);
   int z=y[i+1]+(int)((y[i]-y[i+1])*u*u);
   box(j,v,1,251-v,i==row?0x4b4030:0x16423e);line(j,v,j+1,z,col);
  }
  int k=fields[4][i];char s[128];char *label[]={"A  Ataque","D  Queda","S  Nivel","R  Soltura"};
  int t=22+150*i;box(t,269,144,74,i==row?0x284055:tile);
  txt(t+10,276,16,col,label[i]);
  if(i==2)sprintf(s,"%d %%",ext[SUS]);else sprintf(s,"%.2f s",seconds(*control(k)));
  txt(t+10,302,22,snow,s);
 }
 if(stage){
  int i=stage-1;int j=x[i]+(x[i+1]-x[i])*(i==2?.5f:progress);
  box(j-4,247-(int)(env*100),9,9,snow);
 }
 txt(24,357,16,gray,"Cima / baixo   Etapa     Esq / dir   Valor     S   Continuo");
}
static void eqPanel(void){
 char *freq[]={"63","160","400","1k","2,5k","6,3k","16k"};
 char s[128];
 for(int i=0;i<7;i++){
  int x=25+85*i,val=ext[i],cy=241-6*val;
  U col=i==row?amber:accent;
  box(x,144,78,218,i==row?0x253e55:tile);
  box(x+38,169,3,145,edge);box(x+9,241,60,1,gray);
  box(x+36,cy<241?cy:241,7,abs(val)*6,col);box(x+17,cy-4,45,9,col);
  sprintf(s,"%+d",val);txt(x+20,144,16,col,s);
  txt(x+18,327,16,snow,freq[i]);
 }
 sprintf(s,"%d Hz     %+d dB      X  Zerar banda      Y  Zerar EQ",hz[row],ext[row]);
 txt(24,371,16,accent,s);
}
static void xyPanel(void){
 axes(36,158,303,176);
 int x=36+ext[CUT]*303/100,y=334-ext[RES]*176/100;
 U col=ext[BYPASS]?gray:accent;
 box(x,158,1,176,col);box(36,y,303,1,col);box(x-6,y-6,13,13,col);box(x-3,y-3,7,7,bg);
 char s[40];char *labelsXY[]={"Cutoff","Ressonancia","Filtro"};
 for(int i=0;i<3;i++){
  int v=157+i*62;
  txt(372,v,16,i==row?amber:gray,labelsXY[i]);
  if(i==0)sprintf(s,"%.0f Hz",frequency(ext[CUT]));
  if(i==1)sprintf(s,"%d %%",ext[RES]);
  if(i==2)strcpy(s,ext[BYPASS]?"Bypass":"Ligado");
  txt(372,v+20,22,snow,s);
 }
 txt(24,346,16,gray,"Horizontal   Cutoff        Vertical   Ressonancia");
 txt(24,373,16,accent,"X   Bypass       Y   Calibrar joystick       Setas   Editar");
}
static void editor(void){
 char *tabs[]={"V1","V2","V3","FX","ENV","EQ 7","XY","Tom"};
 for(int i=0;i<8;i++){box(20+75*i,92,71,39,i==pg?accent:tile);txt(34+75*i,101,16,i==pg?bg:snow,tabs[i]);}
 if(pg==4)adsrPanel();
 else if(pg==5)eqPanel();
 else if(pg==6)xyPanel();
 else{
  char *names[][6]={{"Timbre","Volume","Oitava","Cutoff","Ressonancia","Silenciar"},{"Reverb","Shimmer","Cauda","Master"},{"Nota","Oitava base","Harmonia"}};
  char s[64];
  for(int i=0;i<sizes[pg];i++){
   int k=fields[pg][i],v=*control(k),y=145+41*i;
   if(row==i){box(20,y,600,38,0x203749);box(20,y,5,38,accent);}
   txt(36,y+5,22,snow,names[pg<3?0:pg==3?1:2][i]);sprintf(s,"%d %%",v);
   if(pg<3){if(i==0)strcpy(s,tone[v]);if(i==2)sprintf(s,"%+d",v-1);if(i==3)sprintf(s,"%.0f Hz",cutoff(v));if(i==5)strcpy(s,v?"Sim":"Nao");}
   if(pg==7){if(i==0)strcpy(s,note[v]);if(i==1)sprintf(s,"%d",v);if(i==2)strcpy(s,mode[v]);}
   box(246,y+17,165,5,edge);box(246,y+17,165*(v-minval(k))/(maxval(k)-minval(k)),5,i==row?accent:gray);
   txt(433,y+5,22,i==row?accent:snow,s);
  }
  if(pg==7||pg==3)filterLabel(24,348);
 }
 txt(24,406,16,snow,"L1 / R1   Pagina     A   Tocar / parar     B   Ao vivo");
 txt(24,440,16,accent,msg[0]?msg:"START   Salvar     SELECT   Carregar     Ambos   Sair");
}
static void controlsScreen(void){
 char s[70];
 if(learning>=0){
  txt(24,115,22,accent,"CALIBRAR JOYSTICK");
  txt(24,176,16,gray,"Use o mesmo analogico nos dois movimentos.");
  txt(24,224,22,snow,learning==0?"1 / 2    Mova para a DIREITA":learning==2?"2 / 2    Mova para CIMA":"Solte e deixe o analogico centralizar");
  txt(24,322,16,gray,"B   Pular e usar as setas na pagina XY");
  return;
 }
 txt(24,115,22,accent,"CONFIGURAR CONTROLES");
 sprintf(s,"Passo %d de 12",cal+1);txt(24,169,22,gray,s);
 txt(24,224,34,snow,keys[cal]);txt(24,302,22,snow,"Pressione e solte o controle indicado.");
 txt(24,352,16,gray,"Use o direcional digital. Deixe os analogicos em repouso.");
 txt(24,400,16,accent,msg);
}
void draw(void){
 char s[120];
 box(0,0,640,480,bg);
 txt(20,9,16,snow,"PAD Continuo R36S");
 sprintf(s,"%s%d  /  %s",note[p[4][3]],p[4][4],mode[p[4][5]]);
 txt(235,8,16,accent,mixer?"MIXER":live?"AO VIVO":s);
 txt(496,9,16,playing?accent:gray,playing?"TOCANDO":"EM PAUSA");
 if(cal<12||learning>=0){controlsScreen();return;}
 meter();
 if(mixer){
  txt(24,96,22,snow,s);txt(355,96,22,accent,labels[param]);
  for(int l=0;l<3;l++){
   int y=139+l*70,val=p[l][par[param]];
   box(22,y,596,65,l==sel?0x213b4a:tile);
   if(l==sel)box(22,y,5,65,accent);
   sprintf(s,"%d   %s",l+1,tone[p[l][0]]);txt(38,y+6,22,snow,s);
   txt(40,y+37,16,solo==l?accent:gray,solo==l?"SOLO":(solo>=0||p[l][5])?"MUDO":"ATIVO");
   box(234,y+30,216,8,edge);box(234,y+30,216*val/100,8,l==sel?accent:0x8faece);
   if(param==1)sprintf(s,"%.0f Hz",cutoff(val));else sprintf(s,"%d %%",val);
   txt(475,y+19,22,snow,s);
  }
  filterLabel(24,354);
  txt(24,387,16,snow,"X   Mudo      Y   Solo      L1 / R1   Parametro      B   Editar");
  txt(24,429,16,accent,msg[0]?msg:"SELECT   Ao vivo                   START   Salvar");
  return;
 }
 if(!live){editor();return;}
 int m=p[4][5],r=p[4][3],o=p[4][4];
 box(21,94,598,98,tile);
 sprintf(s,"%s%s",note[r],suffix[m]);txt(36,99,34,accent,s);
 sprintf(s,"Base %s%d   /   %s",note[r],o,mode[m]);txt(36,155,16,snow,s);
 txt(316,105,16,gray,"NOTAS DO ACORDE");
 s[0]=0;for(int j=1;j<=ch[m][0];j++){strcat(s,note[(r+ch[m][j])%12]);if(j<ch[m][0])strcat(s,"  ");}
 txt(316,138,22,snow,s);
 for(int l=0;l<3;l++){
  int x=24+200*l,muted=solo>=0?solo!=l:p[l][5];
  txt(x,202,22,muted?gray:snow,tone[p[l][0]]);
  box(x,240,185,6,edge);box(x,240,muted?0:185*p[l][1]/100,6,accent);
 }
 filterLabel(24,266);
 txt(24,308,16,snow,"Esq / dir   Semitom     Baixo / cima   Tom     L1 / R1   Acorde");
 txt(24,341,16,snow,"X   Maior / menor    Y   Setimas    A   Tocar / parar    B   Mixer");
 txt(24,381,16,gray,"SELECT   # / b          START   Salvar          Ambos   Sair");
 txt(24,429,16,accent,msg[0]?msg:solo>=0?"SOLO ativo - B para abrir o mixer":"2.2    B duas vezes para editar EQ, envelope e filtro");
}
