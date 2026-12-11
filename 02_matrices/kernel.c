/* Baseline i-j-k: B is read with a stride of n elements.
 * Deliberately simple reference, not a competitive optimized baseline. */
#include <stddef.h>
#include <stdint.h>
/* Exact arithmetic modulo 2^32; caller owns all buffers. */
int ese_mul_v1(size_t n,const uint32_t *a,const uint32_t *b,uint32_t *c){
 if(!n||n>2048||!a||!b||!c)return 1;
 for(size_t i=0;i<n;i++)for(size_t j=0;j<n;j++){
 uint32_t s=0; for(size_t k=0;k<n;k++)s+=a[i*n+k]*b[k*n+j]; c[i*n+j]=s;}
 return 0;
}
