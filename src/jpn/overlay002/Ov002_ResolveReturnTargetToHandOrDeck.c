typedef unsigned short u16;
typedef unsigned char u8;

extern int Ov002_IsTargetStillThere(void *self, int idx, int out);
struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *p, int a);
extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);
extern int Ov002_ReturnSlotToDeck(void *p, int a, int b);
extern int Ov002_ReturnSlotToHand(void *p, int a, int b);

int Ov002_ResolveReturnTargetToHandOrDeck(void *p) {
    int v;
    int a, b;
    if (Ov002_IsTargetStillThere(p, 0, 0)) {
        v = Ov002_GetTargetSlot(p, 0);
        a = v & 0xff;
        b = ((u16)v >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(p, a, b)) {
            Ov002_ReturnSlotToDeck(p, a, b);
        }
    }
    if (Ov002_IsTargetStillThere(p, 1, 0)) {
        v = Ov002_GetTargetSlot(p, 1);
        a = v & 0xff;
        b = ((u16)v >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(p, a, b)) {
            Ov002_ReturnSlotToHand(p, a, b);
        }
    }
    return 0;
}
