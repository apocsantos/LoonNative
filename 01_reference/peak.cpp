/* Stateless COLD candidate. No C++ types cross the C ABI.
 * Linear scan avoids sorting, temporary allocations and copying. */
#include "abi.h"
uint32_t ese_abi(void) { return 1; }
int ese_compute(const int32_t *v, size_t n, int64_t *out) {
    if (!v || !out || !n || n > ESE_MAX) return 1;
    int32_t peak = v[0];
    for (size_t i = 1; i < n; ++i) if (v[i] > peak) peak = v[i];
    *out = peak; return 0;
}
