/* Wifi_SetUpGameSession: sequential subsystem-setup sequence. Each step gets a
 * fresh handle via func_02032638() (never cached across calls) and
 * configures it. Bails with -1 (calling func_02093b08() first) if either
 * the initial func_02033090 or the final func_02033584 call reports a
 * negative result.
 */

extern void *func_02032638(void);
extern int   func_02033090(void *ctx, int n, void *fp1, void *fp2);
extern void  func_02093b08(void);
extern void  func_02033578(void *ctx, int a, int b);
extern void  func_02032e2c(void *ctx, unsigned int tag);
extern void  func_02033568(void *ctx, int n, void *a, void *b);
extern void  func_02032f20(void *ctx, void *fp);
extern int   Link_GetLocalPlayerId(void *ctx, void *addr);
extern void  func_020339f8(void *ctx, int n, void *addr);
extern int   func_02033584(void *ctx, int a, int b);

extern void func_02034144(void);
extern void func_02034154(void);
extern void func_020343e0(void);

extern unsigned char data_020fe38c;
extern unsigned char data_020fe398;

int Wifi_SetUpGameSession(void *p) {
    void *ctx;
    int r;
    char *r4;
    int result;

    ctx = func_02032638();
    r = func_02033090(ctx, 0x3c, func_02034144, func_02034154);
    if (r < 0) {
        func_02093b08();
        return -1;
    }

    ctx = func_02032638();
    func_02033578(ctx, 0, 0);

    ctx = func_02032638();
    func_02032e2c(ctx, 0x4159584a);

    ctx = func_02032638();
    func_02033568(ctx, 0x2a0f, &data_020fe38c, &data_020fe398);

    ctx = func_02032638();
    func_02032f20(ctx, func_020343e0);

    ctx = func_02032638();
    *(int *)((char *)ctx + 0xea8) = 0x7530;
    r4 = (char *)p + 0x84 + 0x400;
    result = Link_GetLocalPlayerId(ctx, (char *)p + 0x84);
    *(unsigned short *)((char *)p + 0x400 + 0x84) = result << 11;
    *(unsigned short *)(r4 + 2) = 0;
    *(unsigned short *)(r4 + 4) = 0;
    *(unsigned char *)(r4 + 6) = 3;

    ctx = func_02032638();
    func_020339f8(ctx, 8, r4);

    ctx = func_02032638();
    r = func_02033584(ctx, 2, 0x400);
    if (r >= 0) {
        return 0;
    }

    func_02093b08();
    return -1;
}
