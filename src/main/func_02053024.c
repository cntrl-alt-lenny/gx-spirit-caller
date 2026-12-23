/* func_02053024: copy header, init 0x400 crc buffer, store result + set flag.
 * r0=self, r1=src, r2=val. _LIT0 = 0xedb88320 (CRC32 reversed poly).
 */

typedef struct { unsigned int a, b, c; } Tri;

typedef struct {
    char         _pad0[0x10];
    Tri          hdr;      /* +0x10 .. +0x1b */
    int          f1c;      /* +0x1c */
    unsigned int f20;      /* +0x20 (flags) */
    char         _pad1[0x18];
    int          f3c;      /* +0x3c */
} Obj;

extern void func_020a67cc(void *buf, unsigned int poly);
extern int  func_020a66e8(void *buf, void *self, int len);

void func_02053024(Obj *self, Tri *src, int val) {
    unsigned char buf[0x400];

    self->hdr = *src;
    self->f1c = val;
    func_020a67cc(buf, 0xedb88320);
    self->f3c = func_020a66e8(buf, self, 0x3c);
    self->f20 |= 1;
}
