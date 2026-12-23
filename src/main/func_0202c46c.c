/* func_0202c46c: p = data_0219a93c.p1; return p->base8 + p->arr[idx].v4;
 * arr (stride 8, field @+4) at p+0x0, base8 at p+0x8 (gap at +4 -> two
 * separate ldr, no ldmia). Sibling of matched func_0202c44c/func_0202b7cc. */

typedef struct Elem0202c46c {
    char _pad_00[0x4];
    int  v4;             /* +0x4 (stride 8) */
} Elem0202c46c;

typedef struct Inner0202c46c {
    Elem0202c46c *arr;   /* +0x0 */
    char          _pad_04[0x4];
    char         *base8; /* +0x8 */
} Inner0202c46c;

typedef struct Ctx0202c46c {
    char           _pad_00[0x4];
    Inner0202c46c *p1;   /* +0x4 */
} Ctx0202c46c;

extern Ctx0202c46c data_0219a93c;

char *func_0202c46c(int idx) {
    Inner0202c46c *p = data_0219a93c.p1;
    return p->base8 + p->arr[idx].v4;
}
