/* Scene_RunSaveReset: flag dispatch — read `gKeys.flags`, fork on
 * bit-3 set (call helper1) or any of bits 0..2 + 8..13 set (return 1),
 * else call helper2 with the mask and return 0.
 *
 *     stmfd sp!, {r3, lr}
 *     ldr   r0, .L_data           ; r0 = &gKeys
 *     ldrh  r1, [r0, #0x54]
 *     tst   r1, #0x8
 *     beq   .L_no_bit3
 *     bl    Save_DeleteAll
 *     mov   r0, #0x1
 *     ldmia sp!, {r3, pc}
 * .L_no_bit3:
 *     ldr   r0, .L_mask           ; r0 = 0x2f07
 *     tst   r1, r0
 *     movne r0, #0x1
 *     ldmneia sp!, {r3, pc}        ; return 1 if any of those bits set
 *     bl    Scene_DrawConfirmHint          ; r0 still = 0x2f07
 *     mov   r0, #0x0
 *     ldmia sp!, {r3, pc}
 * .L_data: .word 0x02104acc
 * .L_mask: .word 0x00002f07
 *
 * 15 insns + 2 pool = 0x44 bytes. Shape-clone family of 3 (differ only
 * in the bl targets):
 *   Scene_RunSaveReset → bl Save_DeleteAll + bl Scene_DrawConfirmHint
 *   Scene_RunLoad → bl Save_Read + bl Scene_DrawConfirmHint
 *   Scene_RunSave → bl Save_Write + bl Scene_DrawConfirmHint
 *
 * The clones share the constant 0x2f07 — mwcc loads it once into r0 for
 * the `tst` and reuses the same register as the helper2 argument.
 */

#include <nitro/types.h>

typedef struct {
    u8  _pad[0x54];
    u16 flags;
} state_0200aae4_t;

extern state_0200aae4_t gKeys;
extern int Save_DeleteAll(void);
extern int Scene_DrawConfirmHint(void);

int Scene_RunSaveReset(void) {
    if (gKeys.flags & 0x8) {
        Save_DeleteAll();
        return 1;
    }
    if (gKeys.flags & 0x2f07) {
        return 1;
    }
    Scene_DrawConfirmHint();
    return 0;
}
