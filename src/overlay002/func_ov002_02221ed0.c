typedef unsigned short u16;
typedef unsigned char u8;

extern int Ov002_IsTargetStillThere(void *p, int a, int b);
struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *p, int a);
extern int func_ov002_0225764c(void *p, int a, int b);
extern int Ov002_ReturnSlotToDeck(void *p, int a, int b);
extern int Ov002_ReturnSlotToHand(void *p, int a, int b);

int func_ov002_02221ed0(void *p) {
    int v;
    int a, b;
    if (Ov002_IsTargetStillThere(p, 0, 0)) {
        v = Ov002_GetTargetSlot(p, 0);
        a = v & 0xff;
        b = ((u16)v >> 8) & 0xff;
        if (func_ov002_0225764c(p, a, b)) {
            Ov002_ReturnSlotToDeck(p, a, b);
        }
    }
    if (Ov002_IsTargetStillThere(p, 1, 0)) {
        v = Ov002_GetTargetSlot(p, 1);
        a = v & 0xff;
        b = ((u16)v >> 8) & 0xff;
        if (func_ov002_0225764c(p, a, b)) {
            Ov002_ReturnSlotToHand(p, a, b);
        }
    }
    return 0;
}
