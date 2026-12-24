/* Ov002_ListCardsForMagicalMallet: thunk — tail-call Ov002_AddToCardList with r1=0xb.
 *
 *     ldr ip, =
 *     mov r1, #0xb
 *     bx  ip
 */

extern void Ov002_AddToCardList(int a, int b, int c);

void Ov002_ListCardsForMagicalMallet(int a, int _unused, int c) {
    Ov002_AddToCardList(a, 0xb, c);
}
