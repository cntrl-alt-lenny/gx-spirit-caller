#include "../game/buddy_service.h"
#include "../game/runtime_state.h"

extern char gAssertFailureFormat[];
extern int printf(const char *fmt, ...);

void Assert_Fail(const char *expr, const char *file, const char *func, int line) {
    printf(gAssertFailureFormat, expr, file, func, line);
    abort();
}
