// Each track owns its delay history and four-line stereo reverberator.
// All memory is static. Control targets are sampled once per audio block.
#define TAP_FADE (F/50)
#define ECHO_SIZE (F+1)
typedef struct {
 float room[4][4096],damped[4],delay[ECHO_SIZE][2];
 float level,decay,echo,feedback,gate;
 int head[4],age,write,valid,tap,next,remaining;
} VoiceFX;
static VoiceFX inserts[3];
typedef struct {float level,decay,echo,feedback,gate;int tap;} FXTarget;
static FXTarget goals[3];

static void setInserts(void){
 for(int l=0;l<3;l++){
  const int *v=ext+FXBASE(l);
  goals[l]=(FXTarget){v[ROOM]*.01f,.46f+v[TAIL]*.0048f,
    v[ECHO]*.01f,v[FEEDBACK]*.01f,solo>=0?solo==l:!p[l][5],v[TIME]*(F/100)};
 }
}
static inline float smoothFX(float a,float target){
 return fabsf(target-a)<.00001f?target:a+.002f*(target-a);
}
static inline float quietFX(float a){return fabsf(a)<1.e-16f?0:a;}

// One equal-gain tap crossfade at a time. Repeated edits coalesce to the last
// requested delay without pitching the buffer or changing feedback stability.
static inline void echoStep(VoiceFX *v,int target,const float in[2],float out[2]){
 if(!v->valid)v->tap=target;
 if(!v->remaining&&target!=v->tap){v->next=target;v->remaining=TAP_FADE;}
 int i=v->write-v->tap;if(i<0)i+=ECHO_SIZE;
 int j=v->write-v->next;if(j<0)j+=ECHO_SIZE;
 float blend=1-v->remaining/(float)TAP_FADE;
 for(int c=0;c<2;c++){
  float x=v->valid>=v->tap?v->delay[i][c]:0;
  if(v->remaining){
   float y=v->valid>=v->next?v->delay[j][c]:0;
   x+=blend*(y-x);
  }
  v->delay[v->write][c]=quietFX(in[c]+v->feedback*x);
  out[c]=x;
 }
 if(v->remaining&&!--v->remaining)v->tap=v->next;
 if(v->valid<F)v->valid++;
 if(++v->write==ECHO_SIZE)v->write=0;
}

static inline void roomStep(VoiceFX *v,const float in[2],float out[2]){
 static const int len[]={1429,1867,2357,2971};
 for(int j=0;j<4;j++){
  float x=v->age>=len[j]?v->room[j][v->head[j]]:0;
  v->damped[j]=quietFX(v->damped[j]+.38f*(x-v->damped[j]));
 }
 float a=v->damped[0],b=v->damped[1],c=v->damped[2],d=v->damped[3];
 // Orthonormal Hadamard matrix with feedback bounded by 0.94.
 float rot[]={a+b+c+d,a-b+c-d,a+b-c-d,a-b-c+d};
 for(int j=0;j<4;j++){
  float w=.5f*in[j&1]+.5f*v->decay*rot[j];
  v->room[j][v->head[j]]=quietFX(w/(1+.08f*fabsf(w)));
  if(++v->head[j]==len[j])v->head[j]=0;
 }
 if(v->age<len[3])v->age++;
 out[0]=a+c;out[1]=b+d;
}
static inline void insertStep(int l,float in[2],float mix[2]){
 VoiceFX *v=inserts+l;const FXTarget *t=goals+l;
 v->gate=smoothFX(v->gate,t->gate);
 v->level=smoothFX(v->level,t->level);
 v->echo=smoothFX(v->echo,t->echo);
 float rv[2]={0},ec[2]={0};
 if(v->level){
  v->decay=smoothFX(v->decay,t->decay);
  roomStep(v,in,rv);
 }else if(v->age){
  v->age=0;for(int j=0;j<4;j++)v->damped[j]=0;
 }
 if(v->echo){
  v->feedback=smoothFX(v->feedback,t->feedback);
  echoStep(v,t->tap,in,ec);
 }else v->valid=v->remaining=0;
 for(int c=0;c<2;c++){
  mix[c]+=in[c]*(1-.32f*v->level)+v->gate*(.59f*v->level*rv[c]+.62f*v->echo*ec[c]);
 }
}
