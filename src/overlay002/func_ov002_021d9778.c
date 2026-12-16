typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u16 value; u16 kind:4; u16 rest:12; } Link;
typedef struct { u32 id:13; u32 flag:1; u32 rest:8; u32 number:8; u32 top:2; char pad[16]; } Card;
typedef struct { u32 low:9; u32 player:1; u32 rest:22; } Context;
typedef struct { char pad[0x30]; Card cards[10]; char tail[0x770]; } Group;
extern Group data_ov002_022cf16c[];
extern int func_ov002_021e30b4(int arg0, int arg1, int arg2);
int func_ov002_021d9778(Link *p, Context *ctx)
{
    if (p->kind == 10) {
        int player = (unsigned char)p->value;
        u32 row = (unsigned char)(p->value >> 8);
        u32 flags = *(u32 *)ctx;
        if (player != ctx->player) {
            u32 row_offset = row * sizeof(Card);
            u32 offset = 0x868 * (player & 1);
            Group *group = (Group *)(offset + (u32)data_ov002_022cf16c);
            if (((Card *)((char *)group->cards + row_offset))->id == 0x18d1) {
                func_ov002_021e30b4(((u32)player << 31 & 0x80000000) | 0x2c4e18d1, (u16)(((Card *)((char *)group->cards + row_offset))->number * 2 + ((Card *)((char *)group->cards + row_offset))->flag), flags);
            }
        }
    }
    return 0;
}
