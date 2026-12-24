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
