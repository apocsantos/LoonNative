#define _POSIX_C_SOURCE 200809L
#include "engine.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <dlfcn.h>
#include <inttypes.h>
/* Standalone worker: caller may supervise it as a separate process.
 * Fixed allowlist prevents arbitrary user-supplied library paths; directory
 * must still be trusted. Dynamic linking itself is not a sandbox. */
typedef uint32_t (*abi_fn)(void);
typedef int (*search_fn)(uint32_t,int32_t*,uint64_t*,uint64_t*);
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
int main(int argc,char**argv){
 if(argc!=3)return 2;
 const char* path=!strcmp(argv[1],"base")?"./libbase.so":!strcmp(argv[1],"cache")?"./libcache.so":NULL;
 char* end;errno=0;unsigned long d=strtoul(argv[2],&end,10);if(!path||errno||*end||d<1||d>5)return 2;
 double t=now();void* h=dlopen(path,RTLD_NOW|RTLD_LOCAL);if(!h)return 4;
 abi_fn abi=(abi_fn)dlsym(h,"ese_abi");search_fn search=(search_fn)dlsym(h,"ese_search");
 if(!abi||!search||abi()!=1){dlclose(h);return 4;}
 double load=now()-t;int32_t score;uint64_t nodes,hits;t=now();int rc=search(d,&score,&nodes,&hits);double compute=now()-t;
 t=now();int close_rc=dlclose(h);double unload=now()-t;if(rc||close_rc)return 5;
 printf("%s,%lu,%d,%" PRIu64 ",%" PRIu64 ",%.9f,%.9f,%.9f\n",argv[1],d,score,nodes,hits,compute,load,unload);return 0;
}
