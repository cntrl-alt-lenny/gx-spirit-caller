/* func_ov002_0228dd24: family cc6d27cc sibling of 0228dc74 — same
 * shape, literal 0x198e.
 */

extern int Ov002_GetSlotCardId(void *self, int);
extern int Ov002_CountListableCards(void *self, int b, int c);

void func_ov002_0228dd24(void *self, int arg1) {
    Ov002_CountListableCards(self, 0x198e, Ov002_GetSlotCardId(self, arg1));
}
