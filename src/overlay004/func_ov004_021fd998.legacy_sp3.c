typedef struct {
    char pad[0xa90];
    unsigned char state;
} Obj;

extern Obj *data_ov004_02293c6c;
extern void func_ov004_021fb304(void);

int func_ov004_021fd998(void) {
    Obj *p = data_ov004_02293c6c;
    if (p->state != 5) {
        return 0;
    }
    p->state = 6;
    func_ov004_021fb304();
    return 1;
}
