/* Text_SetPadding: two adjacent 4-bit inserts into *p[0x24], single store.
 *   p->f_24.f_a = (r1 & 0xf) << 8   -> bits 8..11  (bic #0xf00)
 *   p->f_24.f_b = (r2 & 0xf) << 12  -> bits 12..15 (bic #0xf000)
 * Class D adjacent-bitfield (C-22 recipe, like Text_SetColours). bic+orr per
 * window => separate :4 members; the lsl#28/lsr pair only comes from a
 * bitfield, a plain `& 0xf` mask would emit `and`. Two assigns to the same
 * word coalesce here into the orig's single str (chained orr, one store). */

typedef union {
    unsigned int word;
    struct {
        unsigned int lo  : 8;
        unsigned int f_a : 4;   /* bits 8..11  */
        unsigned int f_b : 4;   /* bits 12..15 */
        unsigned int hi  : 16;
    } b;
} bitfield_24_t;

typedef struct {
    char          _pad0[0x24];
    bitfield_24_t f_24;     /* +0x24 */
} obj_t;

void Text_SetPadding(obj_t *p, unsigned int a, unsigned int b) {
    p->f_24.b.f_a = a;
    p->f_24.b.f_b = b;
}
