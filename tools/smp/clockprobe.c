#define _GNU_SOURCE
#include <sched.h>
#include <time.h>
#include <stdio.h>
#include <stdint.h>
static int64_t ns(void) {
 struct timespec t;
 if(clock_gettime(CLOCK_MONOTONIC,&t))return -1;
 return (int64_t)t.tv_sec*1000000000+t.tv_nsec;
}
int main(void){
 cpu_set_t all,one;
 if(sched_getaffinity(0,sizeof(all),&all))return 1;
 int64_t worst=0,prev=ns();
 int count=0;
 for(int k=0;k<32;k++){
  for(int i=0;i<4;i++)if(CPU_ISSET(i,&all)){
   CPU_ZERO(&one);CPU_SET(i,&one);
   if(sched_setaffinity(0,sizeof(one),&one)||sched_getcpu()!=i)return 2;
   int64_t now=ns(),delta=now-prev;
   if(now<0||delta<0||delta>200000000){
    printf("clock discontinuity on CPU%d delta_ns=%lld\n",i,(long long)delta);return 3;
   }
   if(delta>worst)worst=delta;
   prev=now;count++;
  }
 }
 printf("clock samples=%d cpus=%d worst_gap_ns=%lld\n",count,CPU_COUNT(&all),(long long)worst);
 return 0;
}
