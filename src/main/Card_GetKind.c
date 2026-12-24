/* Card_GetKind: return entry.w1 bit-field [3:0] (4 bits, LSB).
 *
 * One of a 7-function cluster of bit-field getters around 0x0202b6xx
 * - 0x0202b8xx, each calling Card_GetData to get the card entry
 * and extracting a different bit-field from entry.w1:
 *
 *     stmdb sp!, {r3, lr}
 *     bl    Card_GetData            ; entry = card_lookup(id)
 *     ldr   r0, [r0, #0x4]            ; w1 = entry->w1
 *     mov   r0, r0, lsl #0x1c         ; lsl 28
 *     mov   r0, r0, lsr #0x1c         ; lsr 28 → bits [3:0]
 *     ldmia sp!, {r3, pc}
 *
 * 6 insns = 0x18 bytes.
 *
 * Bit-field layout of entry.w1 (LSB-first, derived from the cluster):
 *
 *   [ 3: 0] 4 bits — this function (b8d8)
 *   [ 7: 4] 4 bits — Card_GetAttribute
 *   [11: 8] 4 bits — Card_GetLevel
 *   [14:12] 3 bits — Card_GetIcon
 *   [19:15] 5 bits — Card_GetType
 *   [22:20] 3 bits — Card_GetRarity
 *   [27:23] 5 bits — Card_GetPack
 *   [31:28] 4 bits — (unused)
 */

typedef struct card_entry {
    unsigned int w0;
    unsigned int attr_a : 4;
    unsigned int attr_b : 4;
    unsigned int attr_c : 4;
    unsigned int attr_d : 3;
    unsigned int attr_e : 5;
    unsigned int attr_f : 3;
    unsigned int attr_g : 5;
    unsigned int _pad   : 4;
} card_entry_t;

extern card_entry_t *Card_GetData(int id);

unsigned int Card_GetKind(int id) {
    return Card_GetData(id)->attr_a;
}
