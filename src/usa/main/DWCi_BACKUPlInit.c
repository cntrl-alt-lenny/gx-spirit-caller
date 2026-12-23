/* DWCi_BACKUPlInit: guarded call; on success store (p[0]<<3)-0x400 to a global,
 * return 1; on failure return 0. Two literal 0x20 args share a reg (mov r1,r0). */

extern int func_02043c54(int a, int b, void *p);
extern int data_0219d998;

int DWCi_BACKUPlInit(unsigned short *p) {
    if (func_02043c54(0x20, 0x20, p) == 0) return 0;
    data_0219d998 = (*p << 3) - 0x400;
    return 1;
}
