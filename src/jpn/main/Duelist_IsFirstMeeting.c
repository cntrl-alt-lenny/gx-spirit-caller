/* Duelist_IsFirstMeeting (main, class D, MED) — stride-0x18 SysWork entry, signed 16-bit
 * field read, <=0 test. entry = GetSystemWork() + (Duelist_GetPerson(p0)-1)*0x18;
 * v = (short)entry->field@0xc (lsl#0x10;asr#0x10 sign-extend); return v <= 0.
 * Stride-24 family (cf. src/main/Duelist_GetState.c, func_02018d64.c). The mla
 * `(k-1)*0x18 + base` and signed (x<<16)>>16 are the load-bearing shapes. */
extern char *GetSystemWork(void);
extern int  Duelist_GetPerson(int);

int Duelist_IsFirstMeeting(int p0) {
    char *sys = GetSystemWork();
    int k = Duelist_GetPerson(p0);
    int v = ((int)(*(int *)(sys + (k - 1) * 0x18 + 0xc)) << 0x10) >> 0x10;
    return v <= 0;
}
