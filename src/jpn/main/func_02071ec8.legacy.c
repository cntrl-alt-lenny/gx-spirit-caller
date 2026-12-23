typedef struct sub sub_t;
extern int func_02071fcc(void *a0, void *a1, void *a2);
extern void func_0207205c(unsigned short *header, unsigned short *packet, void *connection);
extern sub_t *func_02072518(void *r0, void *r1);
extern int func_020726f4(int a0, int a1);
extern void func_020917e8(void);
static inline unsigned short Swap16(int value) { return (value >> 8) | (value << 8); }
static inline unsigned int Read32(unsigned short *p) { return (Swap16(p[0]) << 16) | Swap16(p[1]); }
void func_02071ec8(unsigned short *header, unsigned short *packet, void *arg)
{
    sub_t *c;
    if (!func_020726f4(Read32(header + 6), Read32(header + 8))) return;
    if (func_02071fcc(header, packet, arg)) return;
    c = func_02072518(header, packet);
    if (c != 0) {
        func_0207205c(header, packet, c);
        return;
    }
    func_020917e8();
    c = func_02072518(header, packet);
    if (c != 0) func_0207205c(header, packet, c);
}
