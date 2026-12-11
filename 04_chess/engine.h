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
#endif
