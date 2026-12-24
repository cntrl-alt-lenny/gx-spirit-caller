/* SpriteList_LinkEntry: select base table by arg2, then index two short arrays.
 *   base = (arg2==1)? data_02103c8c[0] : (arg2==2)? data_02103c8c[1] : 0;
 *   slot = (s16*)((char*)base + 0xa02 + arg1*2);
 *   src  = *slot;
 *   *(s16*)((char*)base + 0x408 + arg0*12) = src;   // mla r0*12, +0x400, [+8]
 *   *slot = (s16)arg0;
 * Store-order: write dst (+8) THEN write slot. r0=arg0,r1=arg1,r2=sel. */
extern void *data_02103c8c[2];

void SpriteList_LinkEntry(int idx, int slot_i, int sel) {
    char *base;
    short *slot;
    switch (sel) {
    case 1:  base = (char *)data_02103c8c[0]; break;
    case 2:  base = (char *)data_02103c8c[1]; break;
    default: base = 0; break;
    }
    slot = (short *)(base + slot_i * 2 + 0xa02);
    *(short *)(base + idx * 12 + 0x408) = *slot;
    *slot = (short)idx;
}
