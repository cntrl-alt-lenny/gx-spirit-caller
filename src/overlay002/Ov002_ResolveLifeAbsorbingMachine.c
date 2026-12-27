#include "game/ov002_areas.h"

/* Ov002_ResolveLifeAbsorbingMachine: C-39 bit-extract, self passed LAST so the temp
 * register frees up (gotcha 7 — `mov r3, r0` to free r0 for bit0).
 * helper(bit0, 0xb, &func_02221ab8, self); return 0. The pool word is a
 * FUNCTION pointer, not data.
 *
 *     push  {r3, lr}
 *     mov   r3, r0
 *     ldrh  r0, [r3, #0x2]
 *     ldr   r2, .L_02221b20      ; .word func_ov002_02221ab8
 *     mov   r1, #0xb
 *     lsl   r0, r0, #0x1f
 *     lsr   r0, r0, #0x1f        ; bit0
 *     bl    Ov002_FindSlotNodeWhere
 *     mov   r0, #0x0
 *     pop   {r3, pc}
 */

typedef unsigned short u16;

struct S02221af8 {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int func_ov002_02221ab8(void *self, void *arg1);
extern void *Ov002_FindSlotNodeWhere(int player, int slot, void *test, struct S02221af8 *context);

int Ov002_ResolveLifeAbsorbingMachine(struct S02221af8 *self) {
    Ov002_FindSlotNodeWhere(self->bit0, PLAYER_EFFECTS, (void *)func_ov002_02221ab8, self);
    return 0;
}
