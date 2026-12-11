/* ABI v1: caller owns output; no retained pointers or background work.
 * Fixed-width types, no C++ objects crossing the boundary. */
#ifndef ESE_ENGINE_H
#define ESE_ENGINE_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
uint32_t ese_abi(void);
int ese_search(uint32_t depth, int32_t *score, uint64_t *nodes, uint64_t *hits);
#ifdef __cplusplus
}
#endif
#endif
