#define _GNU_SOURCE
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <time.h>
#include <stdint.h>
static long long ms(void){
 struct timespec t;
 if(clock_gettime(CLOCK_MONOTONIC,&t)) _exit(4);
 return (long long)t.tv_sec*1000+t.tv_nsec/1000000;
}
int main(int argc,char **argv){
 cpu_set_t mask;
 if(sched_getaffinity(0,sizeof(mask),&mask)) return 1;
 int n=CPU_COUNT(&mask), failed=0;
 if(n<1||n>4||(argc==2 && n!=atoi(argv[1])))return 2;
 setbuf(stdout,NULL);
 long long start=ms()+100;
 for(int i=0;i<4;i++)if(CPU_ISSET(i,&mask)){
  pid_t p=fork();
  if(p<0)return 3;
  if(!p){
   cpu_set_t one;CPU_ZERO(&one);CPU_SET(i,&one);
   if(sched_setaffinity(0,sizeof(one),&one))_exit(5);
   while(ms()<start)usleep(1000);
   uint32_t v=1; unsigned cycles=0;
   while(ms()-start<1000 && cycles<50000){
    for(int k=0;k<32768;k++) v=v*1664525u+1013904223u;
    cycles++;
   }
   long long delta=ms()-start;
   int here=sched_getcpu();
   printf("cpu%d ran_on=%d ms=%lld blocks=%u checksum=%08x\n",i,here,delta,cycles,v);
   _exit(i!=here||!cycles||delta<1000||delta>1500);
  }
 }
 for(int i=0;i<n;i++){int s;if(wait(&s)<0||!WIFEXITED(s)||WEXITSTATUS(s))failed=1;}
 return failed;
}
