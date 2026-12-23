/* func_ov002_021ae70c: send message 0x31, 10 with a value and, in one word, a halfword, a byte and
 * two nibbles. */
typedef unsigned char u8;
typedef unsigned short u16;

#define PACK_NIBBLES(low, high) ((u8)((u8)((low) & 0xf) | ((u8)((high) & 0xf) << 4)))
#define PACK_BYTES(low, high) ((u16)((u8)(low) | ((u8)(high) << 8)))

extern int func_ov002_0229ade0(int command, int a, int b, int c);

int func_ov002_021ae70c(int a, int b, int c, int d, int e) {
    return func_ov002_0229ade0(0x31, 10, a, (PACK_BYTES(PACK_NIBBLES(c, e), d) << 16) | (u16)b);
}
