#include <math.h>
#include <stdlib.h>
#define WEB
#include "../pad22/src/engine.h"
static short buf[2*N];
int render(void){audio(buf);return (int)buf;}
void set(int i,int v){
 if(i==30){playing=!!v;return;}
 if(i>=31&&i<31+EXTRAS){
  i-=31;if(v>=lo(i)&&v<=hi(i))ext[i]=v;return;
 }
 if(i==31+EXTRAS){if(v>=-1&&v<=2)solo=v;return;}
 if(i>=0&&i<30&&v<=top[i/6][i%6]&&v>=(i>=24&&i<=26?-9:i==28?2:0))p[i/6][i%6]=v;
}
float reading(int index){
 switch(index){
 case 0:return dbRms[0];case 1:return dbRms[1];
 case 2:return dbPeak[0];case 3:return dbPeak[1];
 case 4:return env;case 5:return stage;case 6:return progress;
 default:return 0;
 }
}
