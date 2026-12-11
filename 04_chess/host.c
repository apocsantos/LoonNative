#define _POSIX_C_SOURCE 200809L
#include "engine.h"
#include "policy.h"
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
/* Explicit loading from fixed local names; run only from trusted directory.
 * Not a security boundary: production requires authenticated modules. */
int main(int argc,char**argv){
 if(argc!=5&&argc!=6)return 2;
 const char *variant=!strcmp(argv[1],"auto")?ESE_AUTO_VARIANT:argv[1];
 const char *path=!strcmp(variant,"base")?"./libbase.so":!strcmp(variant,"ab")?"./libab.so":!strcmp(variant,"tt")?"./libtt.so":!strcmp(variant,"mask")?"./libmask.so":!strcmp(variant,"root")?"./libroot.so":!strcmp(variant,"tactical")?"./libtactical.so":!strcmp(variant,"bitboard")?"./libbitboard.so":!strcmp(variant,"positional")?"./libpositional.so":NULL;
 if(!path)return 2;char *end;long d=strtol(argv[3],&end,10);if(*end||d<1||d>8)return 2;
 struct timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);
 void *h=dlopen(path,RTLD_NOW|RTLD_LOCAL);if(!h){fprintf(stderr,"module unavailable\n");return 3;}
 uint32_t (*version)(void)=dlsym(h,"ese_abi_version");if(!version||version()!=2){dlclose(h);return 3;}
 int status=0;struct ese_result r={0};
 if(!strcmp(argv[2],"perft")){uint64_t (*f)(const char*,int)=dlsym(h,"ese_perft");if(!f)status=3;else{r.nodes=f(argv[4],(int)d);if(r.nodes==UINT64_MAX)status=2;}}
 else if(!strcmp(argv[2],"search")){int (*f)(const char*,int,struct ese_result*)=dlsym(h,"ese_search");status=f?f(argv[4],(int)d,&r):3;}else if(!strcmp(argv[2],"iter")&&argc==6){char *e;long ms=strtol(argv[5],&e,10);int completed=0;int (*f)(const char*,int,uint32_t,struct ese_result*,int*)=dlsym(h,"ese_iterative");if(*e||ms<1||ms>60000)status=2;else status=f?f(argv[4],(int)d,(uint32_t)ms,&r,&completed):3;if(!status)fprintf(stderr,"completed_depth=%d\n",completed);}else status=2;
 if(dlclose(h))status=3;clock_gettime(CLOCK_MONOTONIC,&b);
 if(status)return status;
 printf("%llu,%d,%s,%.6f\n",(unsigned long long)r.nodes,r.score,r.move,(b.tv_sec-a.tv_sec)*1000.0+(b.tv_nsec-a.tv_nsec)/1e6);return 0;
}
