/* func_0206b408: look up the singleton's entry for p1, soft-assert if
 * not found, else decrement its refcount; once it hits zero, tear it
 * down via GsHash_DeleteItem. */

extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void *GsServer_GetStringTable(void *unused);
extern void *GsHash_FindItem(void *self, int *key);
extern int GsHash_DeleteItem(void *self, int *value);
extern char data_02101d5c[];
extern char data_02101cd0[];

typedef struct {
    char _pad_4[0x4];
    volatile int f4;
} Result0206b47c;

void func_0206b408(void *self, int p1) {
    int local[3];
    Result0206b47c *result;

    local[0] = p1;
    result = GsHash_FindItem(GsServer_GetStringTable(self), local);

    if (result == 0) {
        Assert_Fail(data_02101d5c, data_02101cd0, 0, 0xf4);
    }
    if (result == 0) return;

    result->f4 -= 1;
    if (result->f4 != 0) return;

    GsHash_DeleteItem(GsServer_GetStringTable(self), local);
}
