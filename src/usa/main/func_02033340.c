typedef struct Ctx02032a34 Ctx02032a34;
extern void func_02032834(int, int, int, int, void *);
extern void func_020329e0(int, int, Ctx02032a34 *);
extern void func_02032bf0(void *, int);
extern void func_02032c74(void *, void *, void *);
extern void func_02032ca8(void *);
extern void func_02032cd8(void *, void *);
extern int func_02046bf4(int, int);
extern int func_02047000(unsigned short *, int, int, int);
extern void func_02047510(void *, void *, int, const char *, const char *, int, int, int, int);
extern int DwcData_SetPlayerTimeout(int, int);
extern int func_02052724(int);
extern int func_02052744(int);
extern int func_02052764(int);
extern int func_02052784(int);
int Wifi_StartLogin(char *self)
{
    char *sub = self + 0xdf4;
    int i;
    int result;
    func_02047510(self + 4, sub + 0x40,
        *(int *)(self + 0xe84), *(char **)(self + 0xe88),
        *(char **)(self + 0xe8c), *(int *)(self + 0xe90),
        *(int *)(self + 0xe94), *(int *)(sub + 0x80),
        *(int *)(self + 0xea4));
    func_02046bf4((int)func_02032834, (int)self);
    func_02052764((int)func_02032c74);
    func_02052744((int)func_02032ca8);
    for (i = 0; i < *(int *)(self + 0xe98); i++)
        DwcData_SetPlayerTimeout((unsigned char)i, 0);
    func_02052784((int)func_02032cd8);
    func_02052724((int)func_02032bf0);
    *(unsigned int *)(self + 0xeac) &= ~0x100;
    result = func_02047000((unsigned short *)(sub + 0xc), 0, (int)func_020329e0, (int)self);
    *(unsigned int *)(self + 0xeac) |= 1;
    return result;
}


