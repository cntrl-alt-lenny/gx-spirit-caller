/* func_ov002_0228dc74: family cc6d27cc — forward Ov002_GetSlotCardId's
 * result to Ov002_CountListableCards(self, 0x157a, result).
 */

extern int Ov002_GetSlotCardId(void *self, int);
extern int Ov002_CountListableCards(void *self, int b, int c);

int func_ov002_0228dc74(void *self, int arg1) {
    return Ov002_CountListableCards(self, 0x157a, Ov002_GetSlotCardId(self, arg1));
}
