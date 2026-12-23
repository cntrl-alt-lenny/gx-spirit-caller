typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Self { u16 card; u16 side:1; u16 :15; u16 f4; u16 low:8; u16 kind:8; };
struct Node0223def4 { char pad[8]; u16 arr8[5]; u16 f18; };
struct Record { u32 card:13; u32 bit:1; u32 pad:8; u32 value:8; u32 pad2:2; };
struct Player { char pad[0x418]; struct Record records[0x114]; };
extern struct Player data_ov002_022cf08c[];
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_0223de04(struct Node0223def4 *self, int idx);
extern int func_ov002_021b939c(u32 key);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_0227ab74(int a, struct Record *b, int c, int d, u32 e);
int func_ov002_022226ec(struct Self *self) {
    int value;
    u16 low;
    u8 side, kind;
    u16 high;
    if (func_ov002_021bc538(self->side) == 0) return 0;
    if (func_ov002_021ca1d8(self->side) == 0) return 0;
    if (self->kind == 1) {
        value = func_ov002_021b939c(func_ov002_0223de04((struct Node0223def4 *)self, 0));
        low = value;
        kind = low >> 8;
        side = value;
        high = (u32)value >> 16;
        if (kind == 14) {
            if (func_ov002_021c3304(self->side, side, high) != 0) {
                struct Record *record;
                int offset = high * 4;
                record = (struct Record *)((char *)&data_ov002_022cf08c[side & 1] + 0x418 + offset);
                func_ov002_0227ab74(self->side, record, 1, 1, (u32)self->card << 16);
                return 0x7f;
            }
        }
    }
    return 0;
}



