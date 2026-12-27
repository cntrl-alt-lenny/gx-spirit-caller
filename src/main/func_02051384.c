/* func_02051384: init call, then populate several fields on the
 * DwcMatch_GetWork() singleton (called fresh, uncached, for each field
 * write) and one byte of data_0219dc8c, kick two more inits, then
 * bail unless both a readiness flag and a field are clear, finally
 * dispatching func_02051618 with the singleton's field_200.
 */

extern char *DwcMatch_GetWork(void);
extern void func_0204f310(int p0, int p1, int p2, int p3);
extern void DwcMatch_SetState(int state);
extern int  func_0204f820(void);
extern int  DwcMatch_CheckGpResult(int r4);
extern int func_02051618(int x);
extern unsigned char data_0219dc8c[];

void func_02051384(int a0, int a1, int a2, int a3, int a4) {
    func_0204f310(2, a0, a1, a2);
    *(int *)(DwcMatch_GetWork() + 0x46c) = a3;
    *(int *)(DwcMatch_GetWork() + 0x470) = a4;
    *(int *)(DwcMatch_GetWork() + 0xf4) = *(int *)(DwcMatch_GetWork() + 0x200);
    *(int *)(DwcMatch_GetWork() + 0x2f0) = 1;
    DwcMatch_GetWork()[0xe] = 0;
    data_0219dc8c[1] = 0;

    DwcMatch_SetState(0xa);
    if (DwcMatch_CheckGpResult(func_0204f820()) != 0) {
        return;
    }
    if (*(int *)(DwcMatch_GetWork() + 0x10) != 0) {
        return;
    }
    func_02051618(*(int *)(DwcMatch_GetWork() + 0x200));
}
