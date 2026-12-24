/* Card_IsElementalOrDestinyHero: C-42 — conditional helper2 + literal-1 + tail-call.
 *
 *   push {r4, lr}; mov r4, r0
 *   bl Card_IsElementalHero         ; helper1(self)
 *   cmp r0, #0; movne r0, #1; popne          ; if != 0, return 1
 *   mov r0, r4
 *   bl Card_IsDestinyHero         ; helper2(self) — tail-call return value
 *   pop {r4, pc}
 */

extern int Card_IsElementalHero(void *self);
extern int Card_IsDestinyHero(void *self);

int Card_IsElementalOrDestinyHero(void *self) {
    if (Card_IsElementalHero(self) != 0) return 1;
    return Card_IsDestinyHero(self);
}
