/* Ov002_CommandReorderDeckCard: decode Ov002_FindCard(f4)'s packed result
 * (byte0/byte1/hi16, same idiom as Ov002_GetCardWordByCopy), gate byte1
 * against f2, then look up a slot via Ov002_GetCardWord, stash its
 * value on the stack, hand it to Ov002_RemoveDeckCardByWord, push it onto the
 * f6-selected list (Ov002_PutOnBottomOfDeck/Ov002_PutOnTopOfDeck), post event 0x14, and always
 * clear ce950.f80c. */
#include "ov002_core.h"

extern int Ov002_FindCard(int val);
extern int *Ov002_GetCardWord(int b0, int b1, int hi);
extern int Ov002_RemoveDeckCardByWord(int flag, int *out);
extern void Ov002_PutOnBottomOfDeck(int arg0, int arg1);
extern void Ov002_PutOnTopOfDeck(int arg0, int arg1);

void Ov002_CommandReorderDeckCard(void) {
    int flag = (*(u16 *)(data_ov002_022ce950 + 0) & 0x8000) != 0;
    u16 f2 = *(u16 *)(data_ov002_022ce950 + 2);
    u16 f4 = *(u16 *)(data_ov002_022ce950 + 4);
    u16 f6 = *(u16 *)(data_ov002_022ce950 + 6);

    int result = Ov002_FindCard(f4);
    u16 lo = (u16)result;
    int b1 = (lo >> 8) & 0xff;

    if (b1 == f2) {
        int b0 = result & 0xff;
        u16 hi = (u16)((unsigned int)result >> 16);
        int *p = Ov002_GetCardWord(b0, b1, hi);
        int local = *p;

        Ov002_RemoveDeckCardByWord(flag, &local);

        if (f6 != 0) {
            Ov002_PutOnBottomOfDeck(flag, (int)&local);
        } else {
            Ov002_PutOnTopOfDeck(flag, (int)&local);
        }

        func_ov002_0229ade0(0x14, flag, 0xd, 0);
    }

    *(int *)(data_ov002_022ce950 + 0x80c) = 0;
}
