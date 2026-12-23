/* func_0207845c: finish the hash of exactly 20 bytes without adding their length: 0x2c zero bytes fill the block, then the
 * 20-byte result is copied out. */
typedef struct {
    unsigned char _pad_00[0x14];
    unsigned int count_hi;
    unsigned int count_lo;
    unsigned char buf[64];
} Ctx;
extern void func_0207850c(Ctx *c, unsigned char *data, unsigned int len);
extern void func_02078d30(void *dst, void *src, int n);
extern unsigned char data_021020b4[64];     /* the hash padding: 0x80, then zeros */

void func_0207845c(Ctx *c, void *out) {
    func_0207850c(c, data_021020b4 + 1, 0x2c);
    func_02078d30(out, c, 0x14);
}
