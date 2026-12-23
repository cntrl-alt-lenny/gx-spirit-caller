typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern u16 data_021a6224[];
extern void func_0208dbfc(int mask);
void func_0208cf48(int v)
{
    u16 c = data_021a6224[0];
    u16 t = data_021a6224[11];
    data_021a6224[0] = ~v & (c | t);
    data_021a6224[11] = v;
    switch (v) {
    case 0x80:
        *(u32 *)0x04001000 |= 0x40000000;
        *(u8 *)0x04000248 = 0x82;
        break;
    case 0:
        *(u32 *)0x04001000 &= ~0x40000000;
        break;
    }
    func_0208dbfc(data_021a6224[0]);
}
