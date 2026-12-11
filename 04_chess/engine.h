#ifndef ESE_CHESS_H
#define ESE_CHESS_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* ABI v1: caller owns buffers; no exceptions or allocations cross boundary. */
struct ese_result { uint64_t nodes; int32_t score; char move[8]; };
int ese_search(const char *fen, int depth, struct ese_result *out);
uint64_t ese_perft(const char *fen, int depth);
#ifdef __cplusplus
}
#endif
/* ABI v2 additions; caller owns output and completed-depth pointer. */
#ifdef __cplusplus
extern "C" {
#endif
uint32_t ese_abi_version(void);
int ese_iterative(const char *, int, uint32_t, struct ese_result *, int *);
#ifdef __cplusplus
}
#endif

#endif
