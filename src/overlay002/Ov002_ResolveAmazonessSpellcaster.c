typedef unsigned short u16;
typedef unsigned char u8;
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Node;
struct Self { u16 id; u16 pad[2]; u16 lo:8; u16 count:8; };
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
int Ov002_ResolveAmazonessSpellcaster(struct Self *self) {
    int a, b;
    int x, y, z, w;
    int first, second;
    if (self->count == 2) {
        a = Ov002_GetTargetSlot((struct node *)self, 0);
        b = Ov002_GetTargetSlot((struct node *)self, 1);
        x = (u8)a;
        y = (u8)((u16)a >> 8);
        z = (u8)b;
        w = (u8)((u16)b >> 8);
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0 &&
            Ov002_IsTargetStillThere((struct Node *)self, 1, 0) != 0) {
            first = Ov002_GetSlotBaseAttack(x, y);
            second = Ov002_GetSlotBaseAttack(z, w);
            Ov002_QueueAddSlotEffect(x, y, self->id, 2, (u16)(second > 65535 ? 65535 : second));
            Ov002_QueueAddSlotEffect(z, w, self->id, 2, (u16)(first > 65535 ? 65535 : first));
        }
    }
    return 0;
}

