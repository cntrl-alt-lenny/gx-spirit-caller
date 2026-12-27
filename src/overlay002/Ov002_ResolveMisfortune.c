typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Card {
    u16 id;
    u16 side:1;
    u16 unused2:13;
    u16 flipped:1;
    u16 unused3:1;
    u16 unused4:5;
    u16 active:1;
    u16 unused5:10;
    u16 pad[9];
    u16 effect;
    u16 owner:1;
    u16 unused6:15;
} Card;
struct Node;
struct node;
struct Header { u16 id; u16 side:1; u16 pad:5; u16 kind:6; u16 rest:4; };
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
int Ov002_ResolveMisfortune(Card *self) {
    int a, b;
    int pair;
    if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0)) {
        pair = Ov002_GetTargetSlot((struct node *)self, 0);
        a = (u8)pair;
        pair = (u16)pair;
        b = (u8)(pair >> 8);
        if (Ov002_EffectStillFitsSlot((int)self, a, b)) {
            Ov002_DealEffectDamage(self, 1 - self->side, Ov002_GetSlotBaseAttack(a, b) / 2);
        }
    }
    if (((struct Header *)self)->kind != 0x23) {
        Ov002_AddPlayerEffect(self->side, self->id, 1, 0);
    }
    return 0;
}



