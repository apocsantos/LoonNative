/* Stateless HOT candidate. Validate ABI arguments before access;
 * 4096 signed 32-bit samples fit safely in a signed 64-bit accumulator. */
#include "abi.h"
uint32_t ese_abi(void) { return 1; }
int ese_compute(const int32_t *v, size_t n, int64_t *out) {
    if (!v || !out || !n || n > ESE_MAX) return 1;
    int64_t sum = 0;
    for (size_t i = 0; i < n; ++i) sum += v[i];
    *out = sum; return 0;
}
