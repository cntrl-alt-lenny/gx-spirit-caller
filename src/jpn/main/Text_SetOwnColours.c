/* Text_SetOwnColours: two adjacent 4-bit inserts into *p[0x24], plus two full
 * stores into global gTextSettings. Hybrid of Text_SetColours (same struct).
 *   p->f_24.f_a = (r1 & 0xf) << 17  -> bits 17..20
 *   p->f_24.f_b = (r2 & 0xf) << 21  -> bits 21..24
 *   gTextSettings.f_8 = r1;  gTextSettings.f_4 = r2;
 * Class D bitfield: bic+orr on each window = separate :4 members (a plain
 * mask folds to `and`; only the bitfield gives the lsl#28/lsr pair). The
 * orig writes [r0,#0x24] TWICE (one RMW per insert) -- two separate field
 * assignments reproduce that. Store order: f_a, f_b, then f_8, f_4. */

typedef union {
    unsigned int word;
    struct {
        unsigned int lo  : 17;
        unsigned int f_a : 4;   /* bits 17..20 */
        unsigned int f_b : 4;   /* bits 21..24 */
        unsigned int hi  : 7;
    } b;
} bitfield_24_t;

typedef struct {
    char          _pad0[0x24];
    bitfield_24_t f_24;     /* +0x24 */
} obj_t;

typedef struct {
    char         _pad0[0x4];
    unsigned int f_4;       /* +0x4 */
    unsigned int f_8;       /* +0x8 */
} state_02102c7c_t;

extern state_02102c7c_t gTextSettings;

void Text_SetOwnColours(obj_t *p, unsigned int a, unsigned int b) {
    p->f_24.b.f_a = a;
    p->f_24.b.f_b = b;
    gTextSettings.f_8 = a;
    gTextSettings.f_4 = b;
}
