typedef struct {
    char pad[0x14];
    int field_14;
} data_arg_t;

extern int Card_GetType(int val);
extern int func_ov002_0223f59c(data_arg_t *a, int b);
extern int func_ov002_021ff310(data_arg_t *a, int b);
extern int func_ov002_0223f938(data_arg_t *a, int b);

int func_ov002_0224419c(data_arg_t *a, int b) {
    if (Card_GetType(a->field_14) == 0x16) {
        return 1;
    }
    if (Card_GetType(a->field_14) == 0x17) {
        return func_ov002_0223f59c(a, b);
    }
    if (func_ov002_021ff310(a, b) == 0) {
        return 1;
    }
    return func_ov002_0223f938(a, b);
}
