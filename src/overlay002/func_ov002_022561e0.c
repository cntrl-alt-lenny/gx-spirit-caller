typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Node { u16 pad[3]; u16 next; } Node;
typedef struct { u16 id; u16 type : 4; u16 sub : 4; u16 rest : 8; } Entry;
extern int func_ov002_02256150(Entry *e);
/* player and slot are plain ints here, as in Ov002_GetLowestSteelScorpionValue.c; the definition spells them u32. */
extern Node *func_ov002_021b42e4(int a, int b,int (*cb)(Node *, u32), u32 arg);
extern int Ov002_GetSlotCardId(int player, int idx);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
extern char data_ov002_022d016c[];
extern char data_ov002_022cf16c[];
int func_ov002_022561e0(void) {
    int player, j, i;
    char *base, *p;
    if ((*(u32 *)(data_ov002_022d016c + 0xd0) & 1) && *(u32 *)(data_ov002_022d016c + 0xd2c) < 9) return 0;
    for (i = 0; i < 2; i++) {
        player = *(int *)(data_ov002_022d016c + 0xcec) ^ i;
        base = data_ov002_022cf16c + (player & 1) * 0x868;
        p = base;
        for (j = 0; j <= 4; j++, p += 0x14) {
            int id = Ov002_GetSlotCardId(player, j);
            if (id == 0x1596 || id == 0x1598) {
                u32 flags = *(u32 *)(p + 0x40);
                if (*(u16 *)(p + 0x38) & ~((flags >> 6) & 1) & ~(((flags >> 1) | (flags >> 2)) & 1)) {
                    if (func_ov002_021b42e4(player, j, (int (*)(Node *, u32))func_ov002_02256150, 0)) {
                        Ov002_DestroySlotByCardId(player, j, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
