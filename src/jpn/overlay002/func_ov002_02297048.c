typedef unsigned short u16;
typedef struct {
    u16 id;
    u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1;
    u16 pad4:6, code:9, pad5:1;
    char pad[14];
    unsigned int value;
} Card;
struct Card97050 { unsigned short id; unsigned short player:1, unused:11, state:2, rest:2; };
struct Slot { unsigned int id:13, bit13:1, pad:8, field8:8, tail:2; };
struct Record { int id; int (*handler)(Card *, Card *); };
extern char data_ov002_022cf08c[];
extern char data_ov002_022d008c[];
extern int func_02031538(int x);
extern int Ov002_GetSlotCardId(int player, int index);
extern int Ov002_FindInHandById(int player, int arg1);
extern int func_ov002_021fc0b0(Card *self, Card *other);
extern int func_ov002_021fc2f8(Card *self, Card *other);
extern void func_ov002_0225968c(int bit0, int val5, int val8, int flag);
extern int func_ov002_022818c4(int arg0);
extern int func_ov002_02296f40(struct Card97050 *card);
int func_ov002_02297048(int player, struct Record *rec) {
    int id = rec->id;
    int j;
    for (j = 0; j < 2; j++) {
        int i = 0;
        int side = player ^ j;
        char *p = data_ov002_022cf08c + (side & 1) * 0x868;
        struct Slot *s = (struct Slot *)(p + 0x30);
        for (; i <= 10; p += 0x14, s = (struct Slot *)((char *)s + 0x14), i++) {

            if (id != Ov002_GetSlotCardId(side, i)) continue;
            if ((*(unsigned int *)(p + 0x40) >> 6) & 1) continue;
            if (((*(unsigned int *)(p + 0x40) >> 1) | (*(unsigned int *)(p + 0x40) >> 2)) & 1) continue;
            if (side != player) {
                if (!func_02031538(id) || !*(u16 *)(p + 0x38)) continue;
            }
            {
            Card card = {0};
            int ok;
            card.id = (u16)id;
            card.side = (u16)side;
            card.zone = (u16)i;
            card.code = (u16)(s->bit13 + (s->field8 << 1));
            card.flip = (u16)(side != player);
            if (*(u16 *)(p + 0x38) != 0) {
                ok = func_ov002_021fc0b0(&card, 0);
            } else {
                ok = func_ov002_021fc2f8(&card, 0);
            }
            if (!ok) continue;
            if (func_ov002_02296f40((struct Card97050 *)&card)) continue;
            if (!rec->handler(&card, 0)) continue;
            *(int *)(data_ov002_022d008c + 0xd6c) = player;
            func_ov002_0225968c(side, i, 0, 3);
            *(int *)(data_ov002_022d008c + 0xd54) = 1;
            return 1;
            }
        }
    }
    {
        int index = Ov002_FindInHandById(player, rec->id);
        if (index >= 0 && func_ov002_022818c4(player)) {
            Card card = {0};
            {
                struct Slot *s = (struct Slot *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x120);
                card.id = s[index].id;
                card.side = (u16)player;
                card.zone = 11;
                card.flip = 0;
                card.code = (u16)(s[index].bit13 + (s[index].field8 << 1));
            }
            if (func_ov002_021fc2f8(&card, 0) && !func_ov002_02296f40((struct Card97050 *)&card) && rec->handler(&card, 0)) {
                *(int *)(data_ov002_022d008c + 0xd6c) = player;
                func_ov002_0225968c(player, 11, index, 3);
                *(int *)(data_ov002_022d008c + 0xd54) = 1;
                return 1;
            }
        }
    }
    return 0;
}
