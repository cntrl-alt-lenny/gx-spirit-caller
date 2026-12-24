/* func_ov002_02203a40: gate chain on a0's bit0, then dispatch:
 * Ov002_CanRemoveFromGrave(bit0,bit0) must pass, func_ov002_021ff320(a0,a1)
 * must pass, then Ov002_SlotHasEffect(bit0,0xb,0x14a0) selects between
 * Ov002_CountMonsters(bit0) > 1 and Ov002_CountListableCards(bit0,val0,0) > 0.
 */
typedef unsigned short u16;

struct SA0 {
    u16 val0;
    u16 bit0 : 1;
};

extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int func_ov002_021ff320(struct SA0 *self, int arg);
extern int Ov002_SlotHasEffect(int bit0, int f0, int zero);
extern int Ov002_CountMonsters(int bit0);
extern int Ov002_CountListableCards(int bit0, u16 f0, int zero);

int func_ov002_02203a40(struct SA0 *a0, int a1) {
    if (Ov002_CanRemoveFromGrave(a0->bit0, a0->bit0) == 0) {
        return 0;
    }
    if (func_ov002_021ff320(a0, a1) == 0) {
        return 0;
    }

    if (Ov002_SlotHasEffect(a0->bit0, 0xb, 0x14a0) != 0) {
        return Ov002_CountMonsters(a0->bit0) > 1 ? 1 : 0;
    }

    return Ov002_CountListableCards(a0->bit0, a0->val0, 0) > 0 ? 1 : 0;
}
