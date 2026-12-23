/* func_0202b060: card-ID → u16 lookup with sentinel. For IDs below
 * 0xfa0 returns 0 (invalid / reserved range); above that, indexes into
 * a u16 table hung off `data_0219a85c.p0->table_34` by `(id - 0xfa0)`.
 *
 * Anchor of the mega-cascade cluster found by #207's
 * `find_mega_cascades.py`: 9 direct callers, 41 indirect at depth 4,
 * 50 functions total. Sibling lookups (`func_0202b08c`, `func_0202b0ac`,
 * `func_0202b2c8`, `func_0202b2e8`, …) all go through the same
 * `data_0219a85c.p0->...` shape with different field offsets.
 *
 * 10 insns + 1 pool word = 0x2c bytes.
 *
 * Note the interleaving: `sub` fills the load-use gap between the
 * two `ldr`s (pool → p0 deref), then `lsl` fills the gap between
 * the p0 deref and the table-34 deref. Classic mwcc-ARM scheduling
 * for 2-level pointer chases.
 */

typedef struct card_inner {
    /* 0x00 ..0x33: other tables (see siblings: 0xc, 0x30) */
    char              _pad_0x00[0x34];
    unsigned short   *table_34;       /* u16 array, id-offset-indexed */
} card_inner_t;

typedef struct card_ctx {
    card_inner_t     *p0;             /* offset 0x0 — ptr to the card inner struct */
    /* rest: 0x8 = void **slot (see func_0202c460) — not modelled here */
} card_ctx_t;

extern card_ctx_t data_0219a85c;

unsigned short func_0202b060(int id) {
    if (id < 0xfa0) return 0;
    return data_0219a85c.p0->table_34[id - 0xfa0];
}
