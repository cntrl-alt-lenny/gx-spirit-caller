/* func_0204be40 (main): clears three fields on the singleton returned by
 * DwcMatch_GetWork() (called fresh each time, never cached across calls),
 * then dispatches on ->f208 / ->f15. */

typedef struct {
    char _pad_00[0x15];
    unsigned char f15;
    char _pad_16[0x17 - 0x16];
    unsigned char f17;
    char _pad_18[0x20 - 0x18];
    int f20;
    char _pad_24[0x1a8 - 0x24];
    unsigned char f1a8;
    char _pad_1a9[0x208 - 0x1a9];
    int f208;
} Singleton;

extern Singleton *DwcMatch_GetWork(void);
extern void DwcMatch_SetState(int x);
extern int  func_0204aaf4(int);
extern int  func_0204f0a8(int x);
extern int  func_0204d284(int a, int b);
extern int  func_0204d438(int);
extern void func_0204bf44(int x);

int func_0204be40(void) {
    int result;

    DwcMatch_GetWork()->f17 = 0;
    DwcMatch_GetWork()->f20 = 0;
    DwcMatch_GetWork()->f1a8 = 0;

    if (DwcMatch_GetWork()->f208 != 0) {
        if (DwcMatch_GetWork()->f15 == 0) {
            DwcMatch_SetState(3);
            result = func_0204f0a8(0);
            if (func_0204aaf4(result) != 0)
                return result;
        } else if (DwcMatch_GetWork()->f15 == 1) {
            DwcMatch_SetState(4);
            result = func_0204d284(DwcMatch_GetWork()->f208, 0);
            if (func_0204d438(result) != 0)
                return result;
        }
    } else {
        func_0204bf44(1);
    }
    return 0;
}
