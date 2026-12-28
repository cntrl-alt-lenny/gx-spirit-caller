/* DwcData_SetReceiveBuffer -> src/main/DwcData_SetReceiveBuffer.legacy_sp3.c (mwcc 1.2/sp4: push{r4-r7,lr}+sub sp,#4+pop pc) */
typedef struct {
    char _pad04[0x4];
    int           f04;   /* +0x4 */
    int           f08;   /* +0x8 */
    char _pad10[0x10 - 0xc];
    int           f10;   /* +0x10 */
    char _pad18[0x18 - 0x14];
    int           f18;   /* +0x18 */
    char _pad1d[0x1d - 0x1c];
    unsigned char f1d;   /* +0x1d */
} Obj;
extern Obj  *DwcData_GetPlayerSlot(int idx);
extern unsigned char DwcData_GetReceiveState(int playerId);

int DwcData_SetReceiveBuffer(int a, int b, int c) {
    Obj *p = DwcData_GetPlayerSlot(a);
    if (DwcData_GetReceiveState(a) == 2)
        return 0;
    p->f04 = b;
    p->f08 = c;
    p->f1d = 1;
    p->f10 = 0;
    p->f18 = 0;
    return 1;
}
