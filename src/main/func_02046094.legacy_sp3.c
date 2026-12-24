/* func_02046094: answer a peer's request, a text like "GPCM3vMAT...", if its version is 3 and a
 * match is being set up or running.
 *
 * mode is volatile: the original reads it again for each test (so also func_02046254,
 * func_02046a5c, func_02046ae0 and func_0204717c). */
#include <runtime/string.h>
#include <runtime/string_size.h>

typedef struct {
    int id;
    int unk4;
    char *text;
} Request;

typedef struct {
    char pad0[0x24];
    int state;
    char pad28[0x341];
    volatile unsigned char mode;
} Context;

extern Context *data_0219daec;
extern char data_020ff90c[];        /* "GPCM" */
extern char data_020ff914[];        /* "MAT" */

/* func_02049270 has no use for the third argument: perhaps it is only left in r2 here. */
extern int func_02049270(int a, Request *request, int c);
extern void func_02050140(int unused, int a1, char *path);
extern int func_020aaddc(const char *s);
extern unsigned int strtoul(const char *str, char **endptr, int base);

void func_02046094(int a, Request *request, int c) {
    char version[12] = {0};
    char *s = request->text;
    unsigned int n;

    if (func_02049270(a, request, c)) return;
    if (memcmp(s, data_020ff90c, func_020aaddc(data_020ff90c))) return;
    s += func_020aaddc(data_020ff90c);
    n = Strchr(s, 'v') - s;
    strncpy(version, s, n);
    if (n > 10) return;
    if (strtoul(version, 0, 10) != 3) return;
    s += n + 1;
    if (memcmp(s, data_020ff914, func_020aaddc(data_020ff914))) return;
    if (data_0219daec->state == 5
        || (data_0219daec->state == 6 && (data_0219daec->mode == 2 || data_0219daec->mode == 3))) {
        s += func_020aaddc(data_020ff914);
        func_02050140(a, request->id, s);
    }
}
