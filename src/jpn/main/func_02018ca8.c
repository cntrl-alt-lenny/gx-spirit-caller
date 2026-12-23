/* func_02018ca8 (main, class D, MED) — stride-0x18 SysWork entry, signed 16-bit
 * field read, <=0 test. entry = GetSystemWork() + (func_020191dc(p0)-1)*0x18;
 * v = (short)entry->field@0xc (lsl#0x10;asr#0x10 sign-extend); return v <= 0.
 * Stride-24 family (cf. src/main/func_02018b8c.c, func_02018d64.c). The mla
 * `(k-1)*0x18 + base` and signed (x<<16)>>16 are the load-bearing shapes. */
extern char *GetSystemWork(void);
extern int  func_020191dc(int);

int func_02018ca8(int p0) {
    char *sys = GetSystemWork();
    int k = func_020191dc(p0);
    int v = ((int)(*(int *)(sys + (k - 1) * 0x18 + 0xc)) << 0x10) >> 0x10;
    return v <= 0;
}
