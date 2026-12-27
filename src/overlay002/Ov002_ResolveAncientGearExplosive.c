typedef unsigned short u16;
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Node;
typedef struct Card { u16 id; u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1; u16 unused4:5; u16 active:1; u16 unused5:10; u16 pad[9]; u16 effect; u16 owner:1; u16 unused6:15; } Card;
struct Row { unsigned id:13; unsigned rest:19; char tail[16]; };
struct SideRow { char prefix[48]; struct Row row; };
extern char data_ov002_022cf16c[];
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Card_GetAttack(int id);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_TryDestroyFirstTarget(void *self);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
int Ov002_ResolveAncientGearExplosive(Card *self) {
    int packed, player, row, amount;
    unsigned base;
    if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
        packed = Ov002_GetTargetSlot((struct node *)self, 0);
        player = packed & 0xff;
        row = ((int)(u16)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot((int)self, player, row) != 0) {
            base = (player & 1) * 0x868 + (unsigned)data_ov002_022cf16c;
            amount = Card_GetAttack(((struct SideRow *)(base + row * 0x14))->row.id) / 2;
            func_ov002_021e2b3c();
            if (Ov002_TryDestroyFirstTarget(self) != 0) {
                Ov002_DealEffectDamage(self, 1 - self->side, amount);
            }
            func_ov002_021e2c5c();
            return 0;
        }
    }
    return 0;
}
