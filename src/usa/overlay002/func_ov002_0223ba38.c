typedef unsigned int u32;
typedef unsigned short u16;
typedef union { u32 word; struct { u32 id:13; u32 rest:19; } bits; } Entry;
struct S {
    char pad0[0x494];
    int head;
    u16 entries[128];
    char pad1[0x104];
    int key, f6a0, count, f6a8, used, flag;
};
extern struct S data_ov002_022ce1a8;
extern int Card_GetFrame(int unused0);
extern int func_02030b30(int a0);
extern int func_02031630(int x);
extern int Ov002_IsCardProhibited(int a, int b);
extern int func_ov002_0223b378(int key);
extern void func_ov002_0223b494(void);
extern Entry *func_ov002_0223b970(int a);
extern int Ov002_FindInHand(u32 a, u32 b);
extern int func_ov002_0223b4dc(int arg0, int arg1);
extern int Ov002_FindCard(int a);
extern int func_ov002_0223b5fc(int arg0, int arg1, int arg2);
int func_ov002_0223ba38(int arg0, int arg1)
{
    int i;
    Entry *p;
    int result;
    if (Card_GetFrame(arg1) != 3) return 0;
    if (Ov002_IsCardProhibited(arg1, -1) != 0) return 0;
    if (func_02030b30(arg1) == 0) return 0;
    data_ov002_022ce1a8.key = arg1;
    data_ov002_022ce1a8.count = func_ov002_0223b378(arg1);
    data_ov002_022ce1a8.used = 0;
    data_ov002_022ce1a8.flag = func_02031630(arg1) == 0;
    func_ov002_0223b494();
    for (i = 0; i < data_ov002_022ce1a8.count; i++) {
        p = func_ov002_0223b970(arg0);
        if (p == 0) return 0;
        data_ov002_022ce1a8.entries[(u32)(data_ov002_022ce1a8.head + data_ov002_022ce1a8.used++) % 128] = ((p->word << 2) >> 24) * 2 + ((p->word << 18) >> 31);
        if (Ov002_FindInHand(arg0, ((p->word << 2) >> 24) * 2 + ((p->word << 18) >> 31)) >= 0) {
            func_ov002_0223b4dc(p->bits.id, 1);
        } else {
            result = Ov002_FindCard(((p->word << 2) >> 24) * 2 + ((p->word << 18) >> 31));
            func_ov002_0223b5fc(result & 255, ((u16)result >> 8) & 255, 1);
        }
    }
    return 1;
}

