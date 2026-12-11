/* Experimental POSIX worker: fixed module allowlist, deterministic bounded
 * input, caller-owned buffers, monotonic timing, checksums and sampled oracle.
 * Load once per batch; unload after all repetitions. Not a security sandbox. */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <dlfcn.h>
#include <errno.h>
typedef int (*kernel)(size_t,const uint32_t*,const uint32_t*,uint32_t*);
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
static uint32_t rng=12345;
static uint32_t next(void){rng=rng*1664525u+1013904223u;return (rng>>16)&15;}
int main(int argc,char **argv){
 if(argc!=4)return 2;
 const char *path=!strcmp(argv[1],"c")?"./libbaseline.so":!strcmp(argv[1],"f")?"./libfast.so":!strcmp(argv[1],"l")?"./liblocal.so":NULL;
 if(!path)return 2;
 char *end;errno=0;unsigned long n=strtoul(argv[2],&end,10);if(errno||*end||!n||n>2048)return 2;
 errno=0;unsigned long reps=strtoul(argv[3],&end,10);if(errno||*end||!reps||reps>20)return 2;
 size_t m=n*n;uint32_t *a=calloc(m,4),*b=calloc(m,4),*c=calloc(m,4);if(!a||!b||!c){free(a);free(b);free(c);return 3;}
 for(size_t i=0;i<m;i++){a[i]=next();b[i]=next();}
 double t=now();void *h=dlopen(path,RTLD_NOW|RTLD_LOCAL);if(!h){fprintf(stderr,"%s\n",dlerror());return 4;}
 kernel f=(kernel)dlsym(h,"ese_mul_v1");if(!f)return 4;double load=now()-t;
 for(unsigned long r=0;r<reps;r++){t=now();if(f(n,a,b,c))return 5;double elapsed=now()-t;uint64_t hash=1469598103934665603ULL;for(size_t i=0;i<m;i++)hash=(hash^c[i])*1099511628211ULL;
 /* Independent exact validation of 64 deterministic cells. */
 for(size_t z=0;z<64;z++){size_t i=(z*97+11)%n,j=(z*53+7)%n;uint32_t s=0;for(size_t k=0;k<n;k++)s+=a[i*n+k]*b[k*n+j];if(s!=c[i*n+j])return 6;}
 printf("%s,%lu,%lu,%.9f,%.9f,%016llx\n",argv[1],n,r,elapsed,load,(unsigned long long)hash);}
 if(dlclose(h))return 7;
 free(a);free(b);free(c);return 0;
}
