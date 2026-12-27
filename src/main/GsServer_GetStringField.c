/* GsServer_GetStringField: soft-assert self!=0. Look up self->field_18 via
 * GsHash_FindItem(handle, &b); if found, return result->f4, else return
 * the caller-supplied fallback c. */

extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_02101d68[];
extern char data_02101d70[];
extern void *GsHash_FindItem(void *self, int *key);

typedef struct {
    char _pad_18[0x18];
    void *field_18;
} Obj02068ab4;

typedef struct {
    char _pad_4[0x4];
    int f4;
} Result02068ab4;

int GsServer_GetStringField(Obj02068ab4 *self, int b, int c) {
    Result02068ab4 *result;
    int local[2];

    if (self == 0) {
        Assert_Fail(data_02101d68, data_02101d70, 0, 0x97);
    }
    if (self == 0) return 0;

    local[0] = b;
    result = GsHash_FindItem(self->field_18, local);
    if (result != 0) {
        c = result->f4;
    }
    return c;
}
