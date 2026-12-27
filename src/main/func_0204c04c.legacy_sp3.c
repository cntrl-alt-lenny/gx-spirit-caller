/* func_0204c04c: 3 guards on DwcMatch_GetWork()'s current fields (each a
 * fresh call, never cached -- matches the documented convention in
 * func_0205000c.legacy_sp3.c / func_02050118.legacy_sp3.c), then on
 * success gathers 5 more DwcMatch_GetWork() pointers, computes a
 * halfword + word lookup, and dispatches to DwcMatch_SendMatchCommand. Final 2
 * calls clear the guard fields back to 0.
 */

extern char *DwcMatch_GetWork(void);
extern int DwcMatch_SendMatchCommand(int type, int b, int c, int d, void *values, int count);

int func_0204c04c(void) {
    int result = 0;
    int local8 = 0;

    if (*(unsigned char *)(DwcMatch_GetWork() + 0x17) == 0) goto exit;
    if (*(int *)(DwcMatch_GetWork() + 0x20) == 0) goto exit;

    {
        char *p1 = DwcMatch_GetWork();
        char *p2 = DwcMatch_GetWork();
        if (*(int *)(p1 + 0x20) == *(int *)(p2 + 0x200)) goto exit;
    }

    {
        char *p1 = DwcMatch_GetWork();
        char *p2 = DwcMatch_GetWork();
        char *p3 = DwcMatch_GetWork();
        char *p4 = DwcMatch_GetWork();
        char *p5 = DwcMatch_GetWork();
        int idx1 = *(unsigned char *)(p5 + 0xd) + 1;
        int idx2 = *(unsigned char *)(p3 + 0xd) + 1;
        unsigned short v1 = *(unsigned short *)(p4 + (idx1 << 1) + 0xa4);
        int v2 = *(int *)(p2 + (idx2 << 2) + 0x24);
        result = DwcMatch_SendMatchCommand(0xc, *(int *)(p1 + 0x20), v2, v1, &local8, 1);
    }

    *(unsigned char *)(DwcMatch_GetWork() + 0x17) = 0;
    *(int *)(DwcMatch_GetWork() + 0x20) = 0;

exit:
    return result;
}
