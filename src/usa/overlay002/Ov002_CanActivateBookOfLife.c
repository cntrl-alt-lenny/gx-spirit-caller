#include "ov002_core.h"
extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int Ov002_CountListableCards(int a, int b, int c);

int Ov002_CanActivateBookOfLife(struct Ov002Self *self, int arg1) {
    int b0 = self->b0;
    if (Ov002_CanRemoveFromGrave(b0, 1 - b0) == 0) return 0;
    b0 = self->b0;
    if (Ov002_CountListableCards(b0, self->f0, 0) == 0) return 0;
    b0 = self->b0;
    if (Ov002_CountListableCards(b0, self->f0, 1) == 0) return 0;
    return ((int (*)(struct Ov002Self *, int))func_ov002_021ff2cc)(self, arg1);
}
