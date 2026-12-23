/* func_020688f8 @ 0x020688f8  (cls D, main) — load u16 field at +0xC, byteswap the two
   bytes, return zero-extended u16. The asr#8 means the loaded value is shifted as signed int. */
typedef unsigned short u16;

typedef struct H { unsigned char pad[0xC]; u16 f; } H; /* +0xC */

u16 func_020688f8(H *p)
{
    int x = p->f;            /* unsigned u16 widened into signed int */
    int hi = (x >> 8) & 0xFF;   /* signed >> => asr#8 */
    int lo = (x << 8) & 0xFF00;
    return (u16)(hi | lo);
}
