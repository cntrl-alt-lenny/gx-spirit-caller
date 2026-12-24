/* Card_GetData: return &entries_30[lookup_u16(id)].
 *
 *     stmdb sp!, {r3, lr}
 *     bl    Card_GetIndex                ; idx = lookup_u16(id)
 *     ldr   r1, =gCardData
 *     ldr   r1, [r1, #0x0]                ; p0
 *     ldr   r1, [r1, #0x30]               ; entries_30
 *     add   r0, r1, r0, lsl #0x3          ; &entries_30[idx]
 *     ldmia sp!, {r3, pc}
 *
 * 7 insns + 1 pool = 0x20 bytes.
 */

typedef struct { unsigned int w0; unsigned int w1; } card_entry_t;

typedef struct card_inner {
    char            _pad_0x00[0x30];
    card_entry_t   *entries_30;
} card_inner_t;

typedef struct card_ctx {
    card_inner_t   *p0;
} card_ctx_t;

extern card_ctx_t gCardData;
extern unsigned short Card_GetIndex(int id);

card_entry_t *Card_GetData(int id) {
    return &gCardData.p0->entries_30[Card_GetIndex(id)];
}
