// Read-only telemetry. No disk or mixer calls in the SDL/audio loop.
#include <pthread.h>
#include <stdatomic.h>
#include <strings.h>
#include <time.h>
#include <errno.h>
typedef unsigned long long Counter;
typedef struct {Counter busy,idle,io;} CpuTime;
static _Atomic int cpuLoad=-1,stopStatus=0;
static int cpuParse(const char *line,CpuTime *out){
 Counter u=0,n=0,s=0,idle=0,io=0,irq=0,soft=0,st=0;
 if(strncmp(line,"cpu ",4))return 0;
 if(sscanf(line+4,"%llu %llu %llu %llu %llu %llu %llu %llu",&u,&n,&s,&idle,&io,&irq,&soft,&st)<4)return 0;
 // user/nice already include guest time.
 *out=(CpuTime){u+n+s+irq+soft+st,idle,io};return 1;
}
static int cpuDelta(CpuTime a,CpuTime b){
 if(b.busy<a.busy||b.idle<a.idle)return -1;
 Counter run=b.busy-a.busy,total=run+(b.idle-a.idle)+(b.io>a.io?b.io-a.io:0);
 return total?(int)(100.0*(double)run/(double)total+.5):-1;
}
static void cpuTick(void){
 static CpuTime last;static int have;
 FILE *f=fopen("/proc/stat","r");char line[384];CpuTime now;
 int valid=f&&fgets(line,sizeof line,f)&&cpuParse(line,&now);
 if(f)fclose(f);
 cpuLoad=have&&valid?cpuDelta(last,now):-1;
 if(valid)last=now;
 have=valid;
}
// Linux power_supply is read only by the monitor thread. Never infer a charge
// percentage from cell voltage. Ignore external controllers and USB supplies.
#include <dirent.h>
#include <ctype.h>
static _Atomic int battery=-1;
static int (*powerInfo)(int *,int *);
#define CHARGING 128
static int prop(const char *folder,const char *key,char data[80]){
 char file[640];int len=snprintf(file,sizeof file,"%s/%s",folder,key);
 if(len<0||len>=(int)sizeof file)return 0;
 FILE *f=fopen(file,"r");if(!f)return 0;
 int ok=fgets(data,80,f)!=NULL;fclose(f);
 if(!ok)return 0;
 data[strcspn(data,"\r\n")]=0;
 return data[0]!=0;
}
static long number(const char *dir,const char *key){
 char buf[80],*end;
 if(!prop(dir,key,buf))return -1;
 errno=0;long n=strtol(buf,&end,10);
 if(errno||end==buf||n<0)return -1;
 while(isspace((unsigned char)*end))end++;
 return *end?-1:n;
}
static int readBattery(const char *root){
 DIR *dir=opendir(root);if(!dir)return -1;
 struct dirent *entry;int result=-1;
 while((entry=readdir(dir))!=NULL){
  char path[512],buf[80];
  if(entry->d_name[0]=='.')continue;
  int n=snprintf(path,sizeof path,"%s/%s",root,entry->d_name);
  if(n<0||n>=(int)sizeof path)continue;
  if(!prop(path,"type",buf)||strcasecmp(buf,"Battery"))continue;
  if(prop(path,"scope",buf)&&!strcasecmp(buf,"Device"))continue;
  if(number(path,"present")==0)continue;
  long percent=number(path,"capacity");
  if(percent<0||percent>100){
   long now=number(path,"charge_now"),full=number(path,"charge_full");
   if(full<=0||now<0||now>full){now=number(path,"energy_now");full=number(path,"energy_full");}
   if(full<=0||now<0||now>full)continue;
   percent=(long)(.5+100.0*now/full);
  }
  result=(int)percent;
  if(prop(path,"status",buf)&&!strcasecmp(buf,"Charging"))result|=CHARGING;
  break;
 }
 closedir(dir);return result;
}
static int powerReading(const char *root){
 int result=readBattery(root);
 if(result<0&&powerInfo){
  int pct=-1,state=powerInfo(NULL,&pct);
  // SDL_POWERSTATE_ON_BATTERY, CHARGING or CHARGED.
  if((state==1||state==3||state==4)&&pct>=0&&pct<=100)
   result=pct|(state==3?CHARGING:0);
 }
 return result;
}
static void *statusLoop(void *unused){
 (void)unused;
 for(unsigned tick=0;!stopStatus;tick=(tick+1)%20){
  if(tick%4==0)cpuTick();
  if(!tick)battery=powerReading("/sys/class/power_supply");
  struct timespec t={0,250000000};
  while(nanosleep(&t,&t)<0&&errno==EINTR&&!stopStatus){}
 }
 return NULL;
}
static pthread_t monitor;
static int monitoring;
static void startStatus(void){
 stopStatus=0;monitoring=pthread_create(&monitor,NULL,statusLoop,NULL)==0;
 if(!monitoring)puts("Telemetria indisponivel");
}
static void endStatus(void){
 if(monitoring){stopStatus=1;pthread_join(monitor,NULL);monitoring=0;}
}
