/* Duelist_GetDuelCount: GetSystemWork table-element byte sum. r0 = idx. Element =
 * work_base + (idx-1)*0x18 (mla r2,(idx-1),#0x18,base). Returns the sum of the
 * three unsigned bytes at +0x14,+0x15,+0x16. asm accumulates add r0,r1(f14),r0(f15)
 * then add r0,r2(f16),r0 -> write (f14+f15)+f16 left-folded to match. Stride 0x18
 * modeled via a 24-byte element struct so mwcc emits the `mla` directly. */
extern char *GetSystemWork(void);
extern int  Duelist_GetPerson(void *);

typedef struct { unsigned char pad[0x14]; unsigned char a, b, c; unsigned char rest[0x18 - 0x17]; } Elem02019604;

int Duelist_GetDuelCount(void *o) {
    Elem02019604 *base = (Elem02019604 *)GetSystemWork();
    int idx = Duelist_GetPerson(o);
    Elem02019604 *e = &base[idx - 1];
    return e->a + e->b + e->c;
}
