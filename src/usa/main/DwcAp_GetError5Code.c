/* DwcAp_GetError5Code: byte-bool conditional const — return -50099 if byte +0xb
 * is zero, else -51099.
 *
 * mwcc emits two pool-word loads with predicated `ldreq`/`ldrne` —
 * the const values can't fit in a single ARM rotated immediate.
 */

typedef struct {
    char          _pad[0xb];
    unsigned char b_b;
} state_b_t;

int DwcAp_GetError5Code(state_b_t *p) {
    return (p->b_b == 0) ? (int)0xffff3c4d : (int)0xffff3865;
}
