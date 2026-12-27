typedef unsigned short u16;
typedef unsigned char u8;
struct Self { u16 id; u16 side:1; u16 rest:15; };
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { char pad[6]; struct { u16 lo:8; u16 hi:8; } count; struct Slot slots[5]; u16 start; };
struct State { char pad[0x5a8]; int state, slot; };
struct Card { int v[11]; };
struct Command { unsigned id:13; unsigned side:1; unsigned rest:18; };
extern struct State data_ov002_022ce288;
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_FindFreeMonsterZone(int);
extern void Ov002_ComputeCardStats(int player, int slot, struct Card *ctx);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_021ca2c8(int, int);
extern int Ov002_IsSummonAttributeValueAllowed(int, int);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern void func_ov002_0227adb8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveSummonUsingTargetStats(struct Self *self) {
    switch (data_ov002_022ce288.state) {
    case 0x80: {
        int pair, side, index;
        struct Card card;

        if (Ov002_CountFreeMonsterZones(self->side) == 0) return 0;
        if (Ov002_CanSpecialSummon(self->side) == 0) return 0;
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
            pair = Ov002_GetTargetSlot((struct node *)self, 0);
            side = (u8)pair;
            index = ((int)(u16)pair >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot((int)self, side, index) != 0) {
                Ov002_ComputeCardStats(side, index, &card);
                if (Ov002_IsSummonAttributeValueAllowed(self->side, card.v[2]) != 0 &&
                    func_ov002_021ca2c8(self->side, card.v[1]) != 0) {
                    struct Command cmd = {0};
                    cmd.id = 0x1608;
                    cmd.side = self->side;
                    data_ov002_022ce288.slot = Ov002_FindFreeMonsterZone(self->side);
                    func_ov002_0227adb8(self->side, &cmd, 1, (self->id << 16) | 1);
                    return 0x7f;
                }
            }
        }
        break;
    }
    case 0x7f: {
        struct Card card;
        int pair, val;
        pair = Ov002_GetTargetSlot((struct node *)self, 0);
        Ov002_ComputeCardStats((u8)pair, ((int)(u16)pair >> 8) & 0xff, &card);
        Ov002_QueueAddSlotEffect(self->side, data_ov002_022ce288.slot, 0x1608, 5, (u16)((u8)((u8)(card.v[2] & 15) | ((u8)(card.v[4] & 15) << 4)) | ((u8)card.v[1] << 8)));
        val = card.v[5];
        if (val > 0xffff) val = 0xffff;
        Ov002_QueueAddSlotEffect(self->side, data_ov002_022ce288.slot, 0x1608, 5, (u16)val);
        val = card.v[6];
        if (val > 0xffff) val = 0xffff;
        Ov002_QueueAddSlotEffect(self->side, data_ov002_022ce288.slot, 0x1608, 5, (u16)val);
        break;
    }
    }
    return 0;
}

