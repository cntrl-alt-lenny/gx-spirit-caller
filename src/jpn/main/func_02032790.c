extern int func_020469f0(int *out);
extern int Dwc_GetLocalPlayerId(void);
extern int func_020527a4(int a, int b, int c);
extern int DwcData_SetPlayerTimeout(int idx, int arg1);

typedef struct {
    char pad[0xe9c];
    int stride;
    int base;
    int unused;
    int value;
} Context;

void func_02032790(Context *ctx) {
    int list;
    int i;
    int skipped;
    int count;
    count = func_020469f0(&list);
    skipped = 0;
    for (i = 0; i < count; i++) {
        int item = ((unsigned char *)list)[i];
        if (item == Dwc_GetLocalPlayerId()) {
            skipped++;
        } else {
            int stride = ctx->stride;
            int base = ctx->base;
            int offset = i - skipped;
            base += offset * stride;
            func_020527a4(item, base, stride);
            DwcData_SetPlayerTimeout(((unsigned char *)list)[i], ctx->value);
        }
    }
}


