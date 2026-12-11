/* Public contract. Caller owns buffers; no pointers retained, threads or callbacks.
 * Single-threaded host; signed 32-bit samples, maximum 4096 per call.
 * Return 0 on success; nonzero leaves output unspecified. */
#ifndef ESE_ABI_H
#define ESE_ABI_H
#include <stdint.h>
#include <stddef.h>
#define ESE_MAX 4096u
#ifdef __cplusplus
extern "C" {
#endif
uint32_t ese_abi(void);
int ese_compute(const int32_t *v, size_t n, int64_t *out);
#ifdef __cplusplus
}
#endif
#endif
