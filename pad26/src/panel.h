static const U snow=0xeaf2ff,gray=0x9db3c7,bg=0x0b1422,tile=0x152536,edge=0x2b4156,amber=0xffc875;
static int stick[4]={-1,1,-1,1},learning=-1;
static int sizes[]={11,11,11,4,4,7,3,3,2,17};
static int fields[][11]={
 {0,1,2,3,4,5,31+FXBASE(0)+ROOM,31+FXBASE(0)+TAIL,31+FXBASE(0)+ECHO,31+FXBASE(0)+TIME,31+FXBASE(0)+FEEDBACK},{6,7,8,9,10,11,31+FXBASE(1)+ROOM,31+FXBASE(1)+TAIL,31+FXBASE(1)+ECHO,31+FXBASE(1)+TIME,31+FXBASE(1)+FEEDBACK},{12,13,14,15,16,17,31+FXBASE(2)+ROOM,31+FXBASE(2)+TAIL,31+FXBASE(2)+ECHO,31+FXBASE(2)+TIME,31+FXBASE(2)+FEEDBACK},{18,19,20,23},
 {21,31+DEC,31+SUS,22},{31,32,33,34,35,36,37},{31+CUT,31+RES,31+BYPASS},{27,28,29},{31+FADE_TIME,31+OVERLAP}
};
static int *control(int i){return i>=31?&ext[i-31]:&p[i/6][i%6];}
static int minval(int i){return i>=31?lo(i-31):i==28?2:0;}
static int maxval(int i){return i>=31?hi(i-31):top[i/6][i%6];}
static void adjust(int i,int d){
 int *v=control(i);*v+=d;if(*v<minval(i))*v=minval(i);if(*v>maxval(i))*v=maxval(i);
 if(i==0||i==6||i==12){
  while(!toneAvailable(i/6,*v))*v+=d>0?1:-1;
 }
 if(i==31+CUT||i==31+RES)ext[BYPASS]=0;
}
static void line(int x,int y,int a,int b,U col){
 int n=abs(a-x)+abs(b-y)+1;
 for(int i=0;i<=n;i++)box(x+i*(a-x)/n,y+i*(b-y)/n,2,2,col);
}
static void speaker(int x,int y,int level,U color){
 box(x,y-4,6,9,color);
 for(int i=0;i<7;i++)box(x+5+i,y-4-i,1,9+2*i,color);
 if(level==0){line(x+15,y-4,x+22,y+3,color);line(x+15,y+3,x+22,y-4,color);return;}
 line(x+15,y-4,x+17,y-1,color);line(x+17,y,x+15,y+3,color);
 if(level>45){line(x+18,y-7,x+21,y-3,color);box(x+21,y-2,2,6,color);line(x+21,y+3,x+18,y+7,color);}
}
static void bars(int x,int y,int count,int value,U color){
 for(int i=0;i<count;i++){
  int fill=value*count-i*100;
  box(x+7*i,y,5,12,edge);
  if(fill>0)box(x+7*i,y,fill>=100?5:(fill*5+99)/100,12,color);
 }
}
static void indicators(void){
 int value=battery,load=cpuLoad,mainVol=p[3][5];char s[40];
 int percent=value<0?-1:value&127;
 int charging=value>=0&&(value&CHARGING);
 U color=percent<0?gray:charging?accent:percent<=15?0xff837a:percent<=30?amber:accent;
 box(20,238,600,40,tile);
 speaker(30,258,mainVol,mainVol?accent:amber);
 txt(64,246,16,gray,"Master");bars(134,252,15,mainVol,0x9bcbff);
 sprintf(s,"%d%%",mainVol);txt(248,246,16,snow,s);
 box(306,246,1,24,edge);
 txt(324,246,16,gray,"CPU");
 if(load<0)strcpy(s,"--");else sprintf(s,"%d%%",load);
 txt(368,246,16,load>=90?amber:snow,s);
 box(426,246,1,24,edge);
 txt(443,246,16,gray,"BAT");
 box(487,248,36,19,color);box(489,250,32,15,tile);box(524,253,3,9,color);
 if(percent>0)box(491,252,(28*percent+99)/100,11,color);
 if(charging){
  line(538,249,532,258,accent);line(532,258,540,258,accent);line(540,258,535,266,accent);
 }
 if(percent<0)strcpy(s,"--%");else sprintf(s,"%d%%",percent);
 txt(551,246,16,color,s);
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
 txt(24,346,16,gray,"X   Direita +   Esquerda -       Y   Cima +   Baixo -");
 txt(24,373,16,accent,"X   Bypass       Y   Calibrar analogico direito");
}
static void libraryPanel(void){
 int g=group(row),start=groupFirst[g],end=groupFirst[g+1];
 if(row>=start+5)start=row-4;
 char s[90];const char *groups[]={"PADS   D","Minor   Bm","Ennui","Trio"};
 for(int j=0;j<4;j++){
  int x=20+151*j;box(x,141,146,30,j==g?0x255852:tile);txt(x+14,144,16,j==g?accent:gray,groups[j]);
 }
 for(int j=start;j<end&&j<start+5;j++){
  int y=179+32*(j-start);
  box(20,y,600,30,row==j?0x263f56:tile);
  if(row==j)box(20,y,5,30,accent);
  txt(36,y+2,16,j==row?accent:snow,timbres[j]);
  if(currentRow()==j)txt(371,y+2,16,accent,"EM USO");
  txt(515,y+2,16,gray,j<11?"D":j<14?"Bm":j<16?"12 tons":"3 vozes");
 }
 sprintf(s,"%02d / %02d   Cima / baixo   Timbre       Esq / dir   Banco",row+1-groupFirst[g],end-groupFirst[g]);
 txt(22,343,16,snow,s);
 txt(22,373,16,accent,g<2?"X   Tom original      Y   Manter tom      B   Voltar":"X ou Y   Aplicar no tom atual       B   Voltar");
}
static void fadePanel(void){
 char s[90];int tm=ext[FADE_TIME],pct=ext[OVERLAP];
 float first=.005f*(100-pct),inv=1.f/(1.f-first);
 txt(26,140,16,accent,"Saida");txt(529,140,16,0x96c5ff,"Entrada");
 int x=32,w=574,y=170,h=87;
 axes(x,y,w,h);
 if(pct)box(x+(int)(first*w),y+1,(int)(.01f*w*pct),h-1,0x203d46);
 for(int i=0;i<w;i++){
  float a,b,c,d;gains(i/(float)w,first,inv,&a,&b);gains((i+1)/(float)w,first,inv,&c,&d);
  line(x+i,y+h-(int)(a*h),x+i+1,y+h-(int)(c*h),accent);
  line(x+i,y+h-(int)(b*h),x+i+1,y+h-(int)(d*h),0x96c5ff);
 }
 if(transitionProgress()>=0)box(x+(int)(w*transitionProgress()),y-3,3,h+6,snow);
 sprintf(s,"Sons juntos   %.2f s",tm*pct*.001f);txt(206,140,16,gray,s);
 for(int i=0;i<2;i++){
  int u=23+301*i;box(u,275,293,70,i==row?0x284055:tile);
  txt(u+13,280,16,i==row?amber:gray,i?"Sobreposicao":"Tempo total");
  if(i)sprintf(s,"%d %%",pct);else sprintf(s,"%.1f s",tm*.1f);
  txt(u+13,303,22,snow,s);
  box(u+120,319,150,5,edge);box(u+120,319,150*(i?pct:tm)/100,5,i==row?amber:accent);
 }
 txt(24,357,16,snow,"Cima / baixo   Controle       Esquerda -    Direita +");
 txt(24,380,16,accent,"X   2 s e 100 %      Y   4 s e 50 %      START   Salvar");
}
static void voicePanel(void){
 const char *label[]={"Timbre","Volume","Oitava","Cutoff","Ressonancia","Silenciar",
                     "Reverb","Cauda","Eco","Tempo","Retorno"};
 const U blue=0x9bcbff;
 txt(28,136,16,row<6?accent:gray,"CAMADA");
 txt(333,136,16,row>=6?blue:gray,"EFEITOS DA CAMADA");
 for(int i=0;i<sizes[pg];i++){
  int k=fields[pg][i],v=*control(k),fx=i>=6,selRow=i==row;
  int x=fx?325:20,y=163+39*(fx?i-6:i);
  U color=fx?blue:accent;
  box(x,y,295,36,selRow?(fx?0x213e5c:0x1b4445):tile);
  if(selRow)box(x,y,4,36,color);
  txt(x+12,y+4,16,selRow?color:snow,label[i]);
  char s[40];
  if(i==0)snprintf(s,sizeof s,"%s",tone[v]);
  else if(i==2)sprintf(s,"%+d",v-1);
  else if(i==3)sprintf(s,"%.0f Hz",cutoff(v));
  else if(i==5)strcpy(s,v?"Sim":"Nao");
  else if(i==6+TIME)sprintf(s,"%d ms",10*v);
  else sprintf(s,"%d %%",v);
  int width=0;for(char *c=s;*c;c++)width+=f16[(int)*c-32][0];
  txt(x+282-width,y+4,16,selRow?color:snow,s);
  if(i!=0&&i!=5){
   box(x+12,y+29,270,3,edge);
   box(x+12,y+29,270*(v-minval(k))/(maxval(k)-minval(k)),3,color);
  }
 }
 txt(336,363,16,blue,"X   Trocar coluna");
}
static void editor(void){
 char *tabs[]={"V1","V2","V3","FX","ENV","EQ 7","XY","Tom","Fade","BIB"};
 for(int i=0;i<10;i++){box(17+61*i,92,57,39,i==pg?accent:tile);txt(22+61*i,101,16,i==pg?bg:snow,tabs[i]);}
 if(pg<3)voicePanel();
 else if(pg==4)adsrPanel();
 else if(pg==5)eqPanel();
 else if(pg==6)xyPanel();
 else if(pg==8)fadePanel();
 else if(pg==9)libraryPanel();
 else{
  char *names[][4]={{"Reverb geral","Shimmer","Cauda geral","Master"},{"Nota","Oitava base","Harmonia"}};
  char s[64];
  for(int i=0;i<sizes[pg];i++){
   int k=fields[pg][i],v=*control(k),y=145+41*i;
   if(row==i){box(20,y,600,38,0x203749);box(20,y,5,38,accent);}
   txt(36,y+5,22,snow,names[pg==3?0:1][i]);sprintf(s,"%d %%",v);
   if(pg==7){if(i==0)strcpy(s,note[v]);if(i==1)sprintf(s,"%d",v);if(i==2)strcpy(s,mode[v]);}
   box(246,y+17,165,5,edge);box(246,y+17,165*(v-minval(k))/(maxval(k)-minval(k)),5,i==row?accent:gray);
   txt(433,y+5,22,i==row?accent:snow,s);
  }
  if(pg==3)filterLabel(24,348);
  if(pg==7){
   txt(24,296,16,snow,"Esquerda   Diminuir      Direita   Aumentar");
   txt(24,330,16,accent,"Y   Conferir lados do direcional");
  }
 }
 txt(24,405,16,snow,(pg<4||pg==5)?"Esq -    Dir +      L1 / R1   Pagina      A   Som      B   Voltar":"L1 / R1   Pagina     A   Tocar / parar     B   Ao vivo");
 txt(24,440,16,accent,msg[0]?msg:"START   Salvar     SELECT   Carregar     Ambos   Sair");
}
static void controlsScreen(void){
 char s[70];
 if(verifying){
  txt(24,100,22,accent,"CONFERIR DIRECIONAL");
  txt(24,154,16,gray,"Solte os botoes. Use a cruz direcional.");
  txt(24,206,34,snow,"Pressione DIREITA");
  box(480,222,48,7,accent);
  for(int j=0;j<21;j++)box(528+j,205+j,1,41-2*j,accent);
  txt(24,286,16,gray,"Se os lados estiverem invertidos, o PAD vai corrigi-los.");
  txt(24,350,16,amber,msg);
  return;
 }
 if(learning>=0){
  txt(24,115,22,accent,"ANALOGICO DIREITO");
  txt(24,176,16,gray,"Use o analogico direito nos dois movimentos.");
  txt(24,224,22,snow,learning==0?"1 / 2    Mova para a DIREITA":learning==2?"2 / 2    Mova para CIMA":"Solte e deixe o analogico centralizar");
  txt(24,322,16,gray,"B   Pular e usar as setas na pagina XY");
  return;
 }
 txt(24,115,22,accent,"CONFIGURAR CONTROLES");
 sprintf(s,"Passo %d de 12",cal+1);txt(24,169,22,gray,s);
 txt(24,224,34,snow,keys[cal]); if(cal==2||cal==3){
  int d=cal==3?1:-1;box(456,241,44,7,accent);
  for(int j=0;j<21;j++)box((d>0?500:455)+d*j,224+j,1,41-2*j,accent);
 }
 txt(24,302,22,snow,"Pressione e solte o controle indicado.");
 txt(24,352,16,gray,"Use o direcional digital. Deixe os analogicos em repouso.");
 txt(24,400,16,accent,msg);
}
void draw(void){
 char s[120];
 box(0,0,640,480,bg);
 txt(20,9,16,snow,"PAD R36S   /   2.6");
 sprintf(s,"%s%d  /  %s",note[p[4][3]],p[4][4],mode[p[4][5]]);
 txt(235,8,16,accent,mixer?"MIXER":live?(p[0][0]>=8?timbres[p[0][0]-8]:p[0][0]==7?"Worship Pad (Ennui)":"AO VIVO"):s);
 txt(496,9,16,playing?accent:gray,playing?"TOCANDO":"EM PAUSA");
 if(cal<12||verifying||learning>=0){controlsScreen();return;}
 meter();
 if(mixer){
  txt(24,96,22,snow,s);txt(355,96,22,accent,labels[param]);
  for(int l=0;l<3;l++){
   int y=139+l*70,val=*control(mixControl(l,param));
   box(22,y,596,65,l==sel?0x213b4a:tile);
   if(l==sel)box(22,y,5,65,accent);
   sprintf(s,"%d   %s",l+1,tone[p[l][0]]);txt(38,y+6,16,snow,s);
   txt(40,y+37,16,solo==l?accent:gray,solo==l?"SOLO":(solo>=0||p[l][5])?"MUDO":"ATIVO");
   box(234,y+30,216,8,edge);box(234,y+30,216*val/100,8,l==sel?accent:0x8faece);
   if(param==1)sprintf(s,"%.0f Hz",cutoff(val));else sprintf(s,"%d %%",val);
   txt(475,y+19,22,snow,s);
  }
  filterLabel(24,354);
  txt(24,387,16,snow,"Esq -   Dir +     X   Mudo     Y   Solo     L1 / R1   Parametro");
  txt(24,429,16,accent,msg[0]?msg:"SELECT   Ao vivo      B   Editar      START   Salvar");
  return;
 }
 if(!live){editor();return;}
 int m=p[4][5],r=p[4][3],o=p[4][4];
 box(21,94,598,86,tile);
 sprintf(s,"%s%s",note[r],!m&&p[0][0]>=19?"m":suffix[m]);txt(36,99,34,accent,s);
 sprintf(s,"Base %s%d   /   %s",note[r],o,mode[m]);txt(36,149,16,snow,s);
 if(p[0][0]>=8){
  sprintf(s,"ORIGEM  %s      %+d st",p[0][0]>=19?"Bm":"D",offset(r,p[0][0])+12*(o+p[0][2]-4));
 }else strcpy(s,p[0][0]==7?"ENNUI   /   12 TONS":"NOTAS DO ACORDE");
 txt(316,105,16,gray,s);
 s[0]=0;for(int j=1;j<=ch[m][0];j++){strcat(s,note[(r+ch[m][j])%12]);if(j<ch[m][0])strcat(s,"  ");}
 txt(316,136,22,snow,s);
 for(int l=0;l<3;l++){
  int x=24+200*l,muted=solo>=0?solo!=l:p[l][5];
  box(x,188,190,41,tile);
  box(x,188,4,41,muted?edge:solo==l?amber:accent);
  sprintf(s,"V%d",l+1);txt(x+11,196,16,muted?gray:solo==l?amber:accent,s);
  txt(x+43,196,16,muted?gray:snow,tone[p[l][0]]);
 }
 indicators();
 filterLabel(24,285);
 txt(24,318,16,snow,"Esq / dir   Semitom - / +       Cima / baixo   Acordes");
 txt(24,347,16,snow,"L1   Maior / menor      R1   Setimas      A   Som      B   Mixer");
 txt(24,379,16,gray,"SELECT   # / b       START   Salvar       START + SELECT   Sair");
 sprintf(s,"Fade   %.1f s      Sobreposicao   %d %%      B x 2   Editor",ext[FADE_TIME]*.1f,ext[OVERLAP]);
 txt(24,418,16,accent,msg[0]?msg:solo>=0?"SOLO ativo - B para abrir o mixer":s);
 box(24,450,590,5,edge);if(transitionProgress()>=0)box(24,450,(int)(590*transitionProgress()),5,accent);
}
