typedef struct Ctx_0204bd8c {
    char pad0[4];
    int **field4;
    char pad1[0x1a8 - 8];
    unsigned char byte_1a8;
} Ctx_0204bd8c;

extern Ctx_0204bd8c *DwcMatch_GetWork(void);
extern void func_02062530(int *p);

void func_0204bd8c(void) {
    DwcMatch_GetWork()->byte_1a8 = 2;
    func_02062530(*DwcMatch_GetWork()->field4);
    DwcMatch_GetWork()->byte_1a8 = 0;
}
