typedef unsigned short u16;
typedef unsigned char u8;
struct F021ff354_F2 { u16 bit0:1; u16 pad6:5; u16 tag6:6; u16 flags:2; u16 rest:2; };
struct F021ff354_F4 { u16 pad6:6; u16 field9:9; u16 top:1; };
struct F021ff354_Self { u16 pad0; struct F021ff354_F2 f2; struct F021ff354_F4 f4; };
struct node { char _pad[8]; u16 arr8[5]; u16 f18; };
struct Other { u16 id; u16 f2; u16 f4; u16 kind:8; u16 rest:8; };
extern int Ov002_CanActivateWithDiscardCost(struct F021ff354_Self *effect, int unused1);
extern int IsValue12D3Or147E(int card);
extern unsigned int Card_GetType(int id);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_GetSlotType(int player, int slot);
extern char data_ov002_022cf1a4[];
int Ov002_CanActivateTheDragonsBead(struct F021ff354_Self *self, struct Other *other) {
    if (Ov002_CanActivateWithDiscardCost(self, (int)other) && other && other->kind == 1 &&
        !IsValue12D3Or147E(other->id) && Card_GetType(other->id) == 0x17) {
        int pair = Ov002_GetTargetSlot((struct node *)other, 0);
        int index = (u8)((u16)pair >> 8);
        int side = (u8)pair;
        if (index <= 4) {
            int value = *(u16 *)(data_ov002_022cf1a4 + (side & 1) * 0x868 + index * 0x14);
            if (value && Ov002_GetSlotType(side, index) == 1) return 2;
        }
    }
    return self->f2.flags == 0;
}


