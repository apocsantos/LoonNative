/* Native host: bounded input, no network, no background workers.
 * Only fixed module names from a trusted installation directory.
 * POSIX reference backend; never run with elevated privileges. */
#define _POSIX_C_SOURCE 200809L
#include "abi.h"
#include "policy.h"
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <inttypes.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

typedef uint32_t (*abi_fn)(void);
typedef int (*compute_fn)(const int32_t *, size_t, int64_t *);
typedef struct { void *handle; compute_fn compute; } Module;
static int load(Module *m, const char *path) {
    m->handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (!m->handle) return 1;
    abi_fn abi = (abi_fn)dlsym(m->handle, "ese_abi");
    m->compute = (compute_fn)dlsym(m->handle, "ese_compute");
    if (!abi || !m->compute || abi() != 1) {
        dlclose(m->handle); *m = (Module){0}; return 1;
    }
    return 0;
}
static int unload(Module *m) {
    int rc = m->handle ? dlclose(m->handle) : 0;
    *m = (Module){0}; return rc;
}
/* Single writer, private working directory. Atomic rename, file and directory
 * sync. No authenticity claim: local trusted directory is a precondition. */
static int commit(int64_t value) {
    char path[] = ".state.XXXXXX";
    int fd = mkstemp(path); if (fd < 0) return 1;
    char buf[64]; int n = snprintf(buf, sizeof buf, "ESE1 %" PRId64 "\n", value);
    int ok = n > 0 && n < (int)sizeof buf && write(fd, buf, (size_t)n) == n && fsync(fd) == 0;
    if (close(fd)) ok = 0;
#ifdef ESE_TEST
    if (ok && getenv("ESE_INTERRUPT")) _exit(77);
#endif
    if (!ok || rename(path, "state.txt")) { unlink(path); return 1; }
    int dir = open(".", O_RDONLY); if (dir < 0) return 1;
    int rc = fsync(dir); if (close(dir)) rc = 1;
    return rc != 0; /* after rename, failure means durability uncertain */
}
int main(void) {
    Module hot = {0}; char line[65536]; int32_t values[ESE_MAX];
    if (SUM_HOT && load(&hot, "./sum.so")) { fputs("sum unavailable\n", stderr); return 2; }
    while (fgets(line, sizeof line, stdin)) {
        if (!strchr(line, '\n')) { fputs("invalid line\n", stderr); unload(&hot); return 2; }
        char *save = NULL, *op = strtok_r(line, " \t\r\n", &save);
        if (!op) continue;
        int is_sum = !strcmp(op, "sum"), is_peak = !strcmp(op, "peak");
        if (!is_sum && !is_peak) { puts("ERR input"); continue; }
        size_t n = 0; int valid = 1; char *tok;
        while ((tok = strtok_r(NULL, " \t\r\n", &save))) {
            char *end; errno = 0; long long x = strtoll(tok, &end, 10);
            if (n == ESE_MAX || errno || *end || x < INT32_MIN || x > INT32_MAX) { valid = 0; break; }
            values[n++] = (int32_t)x;
        }
        if (!valid || !n) { puts("ERR input"); continue; }
        Module cold = {0}; Module *m = is_sum && SUM_HOT ? &hot : &cold;
        if (m == &cold && load(m, is_sum ? "./sum.so" : "./peak.so")) { puts("ERR module"); continue; }
        int64_t out = 0; int rc = m->compute(values, n, &out);
        if (m == &cold && unload(m)) { unload(&hot); return 2; }
        if (rc) { puts("ERR compute"); continue; }
        if (is_sum && commit(out)) { puts("ERR commit (durability uncertain)"); continue; }
        printf("OK %" PRId64 "\n", out);
    }
    int failed = ferror(stdin); return unload(&hot) || failed ? 2 : 0;
}
