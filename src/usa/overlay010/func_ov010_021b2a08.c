extern int func_0208de78(void);
extern int func_0208de24(void);
extern int func_0208ddac(void);
extern int func_0208dd04(void);
extern int Vram_GetBankBaseCD(void);
extern int Vram_GetBankBaseE(void);
extern int func_0208dd64(void);
extern int func_0208dcb4(void);

int func_ov010_021b2a08(int which) {
    switch (which) {
    case 0: return func_0208de78();
    case 1: return func_0208de24();
    case 2: return func_0208ddac();
    case 3: return func_0208dd04();
    case 4: return Vram_GetBankBaseCD();
    case 5: return Vram_GetBankBaseE();
    case 6: return func_0208dd64();
    case 7: return func_0208dcb4();
    default: return 0;
    }
}
