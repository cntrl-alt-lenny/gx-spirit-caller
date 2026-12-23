/* CTRDGi_InitTaskInfo: thunk — `MI_CpuFill8(a, 0, 0x24, d)`. */

extern int MI_CpuFill8(int a, int b, int c, int d);

int CTRDGi_InitTaskInfo(int a, int unused1, int unused2, int d) {
    return MI_CpuFill8(a, 0, 0x24, d);
}
