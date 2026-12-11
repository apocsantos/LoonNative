/* i-k-j: traverse B and C in contiguous rows, reusing A[i,k].
 * No additional matrix allocation; compiler can vectorize inner loop. */
#include <stddef.h>
#include <stdint.h>
#include <string.h>
/* Same loop order as Fortran: isolate algorithm from language. */
int ese_mul_v1(size_t n,const uint32_t *a,const uint32_t *b,uint32_t *c){
 if(!n||n>2048||!a||!b||!c)return 1;
 memset(c,0,n*n*sizeof *c);
 for(size_t i=0;i<n;i++)for(size_t k=0;k<n;k++){
 uint32_t x=a[i*n+k];
 for(size_t j=0;j<n;j++)c[i*n+j]+=x*b[k*n+j];}
 return 0;
}
