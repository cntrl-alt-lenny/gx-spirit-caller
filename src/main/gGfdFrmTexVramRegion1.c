/* gGfdFrmTexVramRegion1 (24 bytes, 4-aligned): GfdTexVramRegion slot 1 -- confirmed
 * sibling of gGfdFrmTexVramRegions (slot 0; typedef + family description in
 * src/main/gGfdFrmTexVramRegions.c), part of the same 5-slot, 24-byte-stride
 * arena/allocator record family (gGfdFrmTexVramRegions, gGfdFrmTexVramRegion1,
 * gGfdFrmTexVramRegion2, gGfdFrmTexVramRegion3, gGfdFrmTexVramRegion4; slots 3/4 not yet
 * carved). Real bytes decode (same field layout as slot 0) to cur=-1,
 * end=-1, base=0, unk_0x0c=1, slot_index=1, unk_0x12=-1 (0xffff),
 * unk_0x14=0x00020000.
 *
 * Consumers:
 *  - NNS_GfdAllocFrmTexVram (`ldr r3, _LIT2`, _LIT2 = gGfdFrmTexVramRegion1)
 *    -- companion-slot lookup: when the slot being walked has
 *    slot_index==0, this slot is used as its paired companion
 *    (`ldrh r4,[r5,#0x10]; cmp r4,#0x0; beq .L_80; mov r4, r3` at
 *    NNS_GfdAllocFrmTexVram, r3 holding this LIT). relocs.txt:
 *    `from:0x0207e098 kind:load to:0x02102138 module:main`.
 *  - NNS_GfdResetFrmTexVramState (`ldr r5, _LIT1`, _LIT1 = gGfdFrmTexVramRegions)
 *    walks all 5 slots via base+0x18*i pointer arithmetic (no separate
 *    reloc per slot; base reloc `from:0x0207e120 kind:load to:0x02102120
 *    module:main`) -- pins the +0x0/+0x4/+0x8/+0xc field roles and
 *    confirms unk_0x0c is read (`ldr ip,[r5,#0xc]; cmp ip,#0x0`) to pick
 *    which cur/end reset pair a slot gets; unk_0x0c=1 here (vs slot 0's
 *    0) selects the strne path (cur=0, end=0x10000) on reset.
 *  - src/main/gGfdNormalTextureSearchOrder.c (pointer table, index 4): relocs.txt
 *    `from:0x0210211c kind:load to:0x02102138 module:main`.
 *
 * CROSS-REGION: no src/jpn/main or src/usa/main file of this name
 * exists (checked directly); moot for build safety regardless, since
 * this unprefixed src/main/ TU is EUR-only by tools/configure.py's
 * region-scoping rule (see gGfdFrmTexVramRegions.c's own precedent note).
 */

typedef struct {
    int cur;          /* +0x00 */
    int end;           /* +0x04 */
    int base;            /* +0x08 -- 0 == slot unused */
    int unk_0x0c;          /* +0x0c */
    short slot_index;        /* +0x10 -- equals this slot's own 0-based index */
    short unk_0x12;            /* +0x12 -- constant 0xffff on every sibling; unread */
    int unk_0x14;                /* +0x14 */
} GfdTexVramRegion;

GfdTexVramRegion gGfdFrmTexVramRegion1 = {
    -1, -1, 0, 1, 1, -1, 0x00020000,
};
