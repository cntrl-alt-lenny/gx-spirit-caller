typedef struct {
    char pad0[0x40];
    unsigned char field40;
    char pad41[0x7f];
    unsigned char fieldC0[4];
    unsigned char fieldC4[4];
    unsigned char fieldC8[4];
    unsigned char fieldCC[0x24];
    unsigned char fieldF0[5];
    unsigned char fieldF5;
    unsigned char fieldF6;
} Ov004Settings;

extern Ov004Settings *func_ov004_021f8b00(void);
extern int func_02044228(unsigned char *p);
extern int func_02044254(const void *a, const void *b);

int func_ov004_021f0218(void)
{
    Ov004Settings *settings = func_ov004_021f8b00();

    if (settings->field40 == 0) {
        return 0;
    }
    if (settings->fieldF6 == 0 && func_02044228(settings->fieldC8) == 0 &&
        func_02044228(settings->fieldCC) == 0) {
        return 0;
    }
    if (settings->fieldF5 == 0) {
        if (func_02044228(settings->fieldC0) == 0) {
            return 0;
        }
        if (func_02044228(settings->fieldC4) == 0) {
            return 0;
        }
        if (func_02044254(settings->fieldC0, settings->fieldF0) == 0) {
            return 0;
        }
    }
    return 1;
}
