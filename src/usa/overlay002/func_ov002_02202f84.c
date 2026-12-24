typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u16 w0;
    u16 bit0 : 1;
    u16 pad1 : 13;
    u16 bit14 : 1;
    u16 pad15 : 1;
} S021ff3bc;
typedef struct { u32 id : 13; u32 rest : 19; } Entry;
extern int Card_IsMonster(int x);
extern int Card_IsToon(int unused0);
extern int Card_IsSpecialSummonOnly(int a);
extern int Ov002_GetSlotEffectValue(int arg0, int arg1, int arg2);
extern u32 Ov002_FindCard(int arg);
extern int Ov002_HasFaceUpToonWorld(int arg);
extern int func_ov002_021c3304(int a, int b, int c);
extern void *Ov002_GetCardWord(int player, int kind, int extra);
extern int func_ov002_021ff2cc(S021ff3bc *p, int unused1);

int func_ov002_02202f84(S021ff3bc *p, int arg) {
    int found;
    u32 packed;
    int idx, kind, side;
    Entry *entry;
    found = Ov002_GetSlotEffectValue(p->bit0, 0xb, 0x1415);
    if (func_ov002_021ff2cc(p, arg) == 0) return 0;
    if (found >= 0) {
        packed = Ov002_FindCard(found);
        idx = (u16)(packed >> 16);
        side = (unsigned char)packed;
        kind = (unsigned char)((u16)packed >> 8);
        entry = Ov002_GetCardWord(side, kind, idx);
        if (kind != 0xe) return 0;
        if (Card_IsMonster(entry->id) != 0) {
            if (func_ov002_021c3304(p->bit0, side, idx) != 0) {
                if (Card_IsToon(entry->id) == 0 || Card_IsSpecialSummonOnly(entry->id) == 0 || Ov002_HasFaceUpToonWorld(p->bit0) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}


