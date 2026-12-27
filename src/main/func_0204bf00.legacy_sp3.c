typedef struct {
    char pad[0x15];
    unsigned char field_15;
} Ctx_0204bf00;

extern Ctx_0204bf00 *DwcMatch_GetWork(void);
extern void func_0204bd8c(void);
extern void func_0204bf44(int action);

void func_0204bf00(void) {
    if (DwcMatch_GetWork()->field_15 == 2) {
        return;
    }
    if (DwcMatch_GetWork()->field_15 == 3) {
        return;
    }
    func_0204bd8c();
    func_0204bf44(1);
}
