// PCM16 little-endian, crossfade baked into the last 200 to 250 ms.
typedef struct {short *data;int frames,channels,rate,fade;double phase[98];} Loop;
static Loop loops[3];
static unsigned u16(unsigned char *s){return s[0]+256u*s[1];}
static unsigned u32(unsigned char *s){return u16(s)+(u16(s+2)<<16);}
static int wav(FILE *f,Loop *w){
 unsigned char h[16];
 if(fread(h,1,12,f)!=12||memcmp(h,"RIFF",4)||memcmp(h+8,"WAVE",4))return 0;
 int chn=0,sr=0;
 for(int z=0;z<256&&fread(h,1,8,f)==8;z++){
 unsigned len=u32(h+4);
 if(len>32000000)return 0;
 if(!memcmp(h,"fmt ",4)){
 if(len<16||fread(h,1,16,f)!=16||u16(h)!=1||u16(h+14)!=16)return 0;
 chn=u16(h+2);sr=u32(h+4);len-=16;
 if((chn!=1&&chn!=2)||(sr!=44100&&sr!=48000)||u16(h+12)!=2*chn)return 0;
 }else if(!memcmp(h,"data",4)&&chn){
 int frames=len/(2*chn),fade=sr/4;
 if(frames<sr||frames>sr*120||len%(2*chn))return 0;
 short *d=malloc(len);if(!d)return 0;
 if(fread(d,1,len,f)!=len){free(d);return 0;}
 *w=(Loop){.data=d,.frames=frames,.channels=chn,.rate=sr,.fade=fade};return 1;}
 if(fseek(f,len+(len&1),SEEK_CUR))return 0;
 }return 0;
}
// Match the common overlap by correlation, preserving equal-length stem timing.
static void blend(void){
 double best=-1e9;int ms=200;
 for(int k=2000;k<=2500;k++){
 double score=0;
 for(int l=0;l<3;l++){
 Loop *w=loops+l;if(!w->data)continue;
 int fade=(w->rate*k+5000)/10000,chn=w->channels;
 double ab=0,aa=1,bb=1;
 for(int i=fade/4;i<3*fade/4;i+=17)for(int c=0;c<chn;c++){
 double a=w->data[i*chn+c],b=w->data[(w->frames-fade+i)*chn+c];
 aa+=a*a;bb+=b*b;ab+=a*b;}
 score+=ab/sqrt(aa*bb);}
 if(score>best){best=score;ms=k;}}
 for(int l=0;l<3;l++){
 Loop *w=loops+l;if(!w->data)continue;
 int fade=w->fade=(w->rate*ms+5000)/10000,chn=w->channels,frames=w->frames;
 short *d=w->data;
 for(int i=0;i<fade;i++)for(int c=0;c<chn;c++){
 int j=(frames-fade+i)*chn+c;
 double a=.5-.5*cos(3.141592653589793*i/(fade-1));
 d[j]=lrint(d[j]*(1-a)+d[i*chn+c]*a);}
 }
}
static int rootMidi=48;
static void samples(void){
 FILE *cfg=fopen("samples/base.txt","r");int n;
 if(cfg){if(fscanf(cfg,"%d",&n)==1&&n>=36&&n<=71)rootMidi=n;fclose(cfg);}
 printf("MIDI base %d\n",rootMidi);
 for(int l=0;l<3;l++){
 char name[48];sprintf(name,"samples/%d.wav",l+1);
 FILE *f=fopen(name,"rb");if(!f)continue;
 if(wav(f,&loops[l])){
 top[l][0]=6;printf("%s OK %d Hz, %d quadros\n",name,loops[l].rate,loops[l].frames);
 }else printf("%s invalido: use PCM16 44100/48000 Hz, 1 a 120 s\n",name);
 fclose(f);}
 blend();
}
static float sample(Loop *w,int key,int c,float step){
 double t=w->phase[key];float frac=t-floor(t);int i=(int)t,j=i+1;if(j==w->frames)j=w->fade;
 int k=w->channels,off=k==1?0:c;
 float a=w->data[i*k+off],b=w->data[j*k+off];
 if(c){t+=step;if(t>=w->frames)t-=w->frames-w->fade;w->phase[key]=t;}
 return (a+(b-a)*frac)/32768.f;
}
