// Each layer owns the outgoing timbre(s), including phases and filter state.
// A new change snapshots their actual amplitudes, never the UI targets.
// A short retirement lane bounds CPU load on repeated key presses.
#define LANES 4
#define RETIRE 480
typedef struct {
 int key;
 float step,ph[2];
 double cursor;
} Source;
typedef struct {
 int id,base,harmony,n;
 float vol,want,g,k,inv,weight,from,norm;
 Source src[5];
 Filter filter[2];
} Lane;
typedef struct {
 Lane v[LANES],retired;
 int active,pos,total,left;
 float inverseHalf,first;
} Track;
static Track tracks[3];
static int xPos,xLength;
static float transitionProgress(void){return xLength&&xPos<xLength?(float)xPos/xLength:-1;}
static inline float sineCurve(float t){
 if(t<=0)return 0;
 if(t>=1)return 1;
 float x=t*(PI*.5f),z=x*x;
 return x*(1+z*(-.166666667f+z*(.0083333333f+z*(-.0001984127f+z*(.00000275573f-z*.000000025052f)))));
}
// At 0% the fades meet at silence. At 100% they are equal-power.
static inline void gains(float t,float first,float inverseHalf,float *a,float *b){
 *a=sineCurve(1-t*inverseHalf);
 *b=sineCurve((t-first)*inverseHalf);
}
static void settings(Lane *v,int l){
 v->want=p[l][1]*.01f;
 v->g=tanf(PI*cutoff(p[l][3])/F);v->k=1.65f-.014f*p[l][4];
 v->inv=1/(1+v->g*(v->g+v->k));
}
static void prepare(Lane *v,int l,int id,int base,int h){
 *v=(Lane){.id=id,.base=base,.harmony=h,.n=ch[h][0]};
 v->norm=1.f/sqrtf(v->n);
 if(id<0)return;
 settings(v,l);v->vol=v->want;
 for(int i=0;i<v->n;i++){
  Source *s=v->src+i;
  int m=base+ch[h][i+1];
  s->key=m;
  if(id>=7){
   float semitones=12*(base/12-4)+(id==7?0:offset(m,id));
   s->step=(44100.f/F)*exp2f(semitones/12.f);
  }
#ifndef WEB
  else if(id==6)s->step=(loops[l].rate/(float)F)*exp2f((m-rootMidi)/12.f);
#endif
  else s->step=2048.f*440/F*exp2f((m-69)/12.f);
 }
}
static int same(Lane *v,int id,int base,int h){
 return v->n&&v->id==id&&v->base==base&&v->harmony==h;
}
static void beginVoices(void){
 int quiet=stage==OFF;
 if(quiet)xLength=0;
 int change=0,buttons=0;
 for(int l=0;l<3;l++){
  Track *t=tracks+l;Lane *last=t->v+t->active;
  int muted=solo>=0?solo!=l:p[l][5];
  if(muted!=(last->id<0))buttons++;
  if(!muted&&last->id>=0&&p[l][0]!=last->id)change=1;
  if(last->base!=12*(p[4][4]+p[l][2])+p[4][3]||last->harmony!=p[4][5])change=1;
 }
 if(buttons>1&&solo<0)change=1;
 for(int l=0;l<3;l++){
  Track *t=tracks+l;
  int id=p[l][0],base=12*(p[4][4]+p[l][2])+p[4][3],h=p[4][5];
  int muted=(solo>=0?solo!=l:p[l][5]);
  if(muted)id=-1;
  Lane *cur=t->v+t->active;
  if(quiet||!cur->n){
   *t=(Track){0};cur=t->v;prepare(cur,l,id,base,h);
   cur->weight=1;continue;
  }
  if((id<0&&cur->id<0)||same(cur,id,base,h)){
   cur->base=base;cur->harmony=h;
   settings(cur,l);continue;
  }
  // Reuse phases when returning to a fading note or timbre.
  int slot=-1,lowest=0;
  for(int j=0;j<LANES;j++){
   Lane *u=t->v+j;
   if(u->weight<t->v[lowest].weight)lowest=j;
   if(same(u,id,base,h))slot=j;
  }
  if(slot<0){
   slot=lowest;Lane *u=t->v+slot;
   if(u->n&&u->weight>0){t->retired=*u;t->left=RETIRE;}
   prepare(u,l,id,base,h);
  }
  // Changes to a library preset can also mute or enable accompaniment.
  // Preserve the levels of the old voices during that same transition.
  for(int j=0;j<LANES;j++){
   Lane *u=t->v+j;u->from=u->weight;
   if(j!=slot&&u->from<.000001f)u->n=0;
  }
  t->active=slot;
  cur=t->v+slot;settings(cur,l);
  t->pos=0;t->total=change?ext[FADE_TIME]*(F/10):F/40;
  t->first=.005f*(100-ext[OVERLAP]);t->inverseHalf=1.f/(1.f-t->first);
  if(change){xPos=0;xLength=t->total;}
 }
}
static inline void voice(Lane *v,int l,float amount,float *mix){
 if(amount<=0||v->id<0)return;
 float val[2]={0,0};
 for(int i=0;i<v->n;i++){
  Source *s=v->src+i;
  for(int c=0;c<2;c++){
   if(v->id>=7)val[c]+=bankSample(v->id,s->key,c,s->step,&s->cursor);
#ifndef WEB
   else if(v->id==6)val[c]+=sample(&loops[l],&s->cursor,c,s->step);
#endif
   else {
    float a=s->ph[c]+s->step*(1+(c?1:-1)*(.0011f+l*.0006f));if(a>=2048)a-=2048;
    s->ph[c]=a;int z=(int)a;float *w=table[v->id];
    val[c]+=w[z]+(a-z)*(w[(z+1)&2047]-w[z]);
   }
  }
 }
 v->vol+=.001f*(v->want-v->vol);
 for(int c=0;c<2;c++){
  Filter *f=v->filter+c;
  float b=(f->a+v->g*(val[c]*v->norm-f->b))*v->inv,low=f->b+v->g*b;
  f->a=2*b-f->a;f->b=2*low-f->b;
  mix[c]+=amount*v->vol*low;
 }
}
static inline void renderVoices(float layers[3][2]){
 if(xPos<xLength)xPos++;
 if(stage==OFF)return;
 for(int l=0;l<3;l++){
  Track *t=tracks+l;float *mix=layers[l];
  if(t->left){
   voice(&t->retired,l,t->retired.weight*t->left/RETIRE,mix);
   t->left--;
  }
  if(t->pos>=t->total){
   voice(t->v+t->active,l,1,mix);
   continue;
  }
  float a,b;gains((float)++t->pos/t->total,t->first,t->inverseHalf,&a,&b);
  for(int j=0;j<LANES;j++){
   Lane *u=t->v+j;if(!u->n)continue;
   float w=u->from*a;
   if(j==t->active)w=u->from?sqrtf(w*w+b*b):b;
   else if(a==0){u->n=0;u->weight=0;continue;}
   u->weight=w;
   if(w>.000001f)voice(u,l,w,mix);
  }
 }
}
