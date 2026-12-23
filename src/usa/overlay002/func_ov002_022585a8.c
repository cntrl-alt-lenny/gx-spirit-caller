typedef unsigned int u32;
typedef struct { u32 low:13; u32 side:1; u32 middle:8; u32 index:8; u32 high:2; } Entry;
typedef struct { char pad[0xcf8]; int phase; char pad2[0x84]; int error; } State;
extern State data_ov002_022d008c;
extern int data_ov002_022cd65c[];
typedef struct { char pad[0x120]; Entry entries[1]; } Row;
extern Row data_ov002_022cf08c[];
extern char data_ov002_022cf1a8[];
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b86c(int id);
extern int func_0202e1e0(int x);
extern int func_02030538(int a);
extern int func_0203141c(int x);
extern int func_0203176c(int x);
extern int func_ov002_021b3dec(int arg0,int arg1,int arg2);
extern int func_ov002_021b8ea0(int arg0);
extern int func_ov002_021bd030(int player,int arg1);
extern int func_ov002_021bd77c(int a,int b);
extern int func_ov002_021c9b08(int arg0,int arg1);
extern int func_ov002_021c9b68(int arg0);
extern int func_ov002_021fd65c(int a,int b,int c);
extern int func_ov002_0226ea58(int a,int b);
extern int func_ov002_0226f3ec(int a,int b);
int func_ov002_022585a8(int card,int player,int slot)
{
    int offset = (player & 1) * 0x868;
    Entry *entry = &((Row *)((char *)data_ov002_022cf08c + offset))->entries[slot];
    int result;
    int index = entry->index * 2 + entry->side;
    result = 0;
    if (player == (data_ov002_022cd65c[1] ^ 1)) return 0;
    if (func_ov002_021bd77c(card,-1)) {
        if (player == data_ov002_022cd65c[1]) data_ov002_022d008c.error=0x10;
        return 0;
    }
    if (!func_ov002_021c9b08(player,card)) {
        if (player == data_ov002_022cd65c[1]) data_ov002_022d008c.error=0x17;
        return 0;
    }
    switch (data_ov002_022d008c.phase) {
    case 2:
    case 4:
        {
        int type = func_0202b824(card);
        switch (type) { case 0x16: case 0x17:
            if (func_ov002_021bd030(player,card)) {
                if (func_ov002_021fd65c(player,slot,card)) result |= 8;
                if (func_ov002_021c9b68(player)) {
                    if (!func_ov002_021b8ea0(card)) result |= 0x80;
                }
            } else { data_ov002_022d008c.error=0xc; }
        break; default:
            if (func_02030538(card)) {
                data_ov002_022d008c.error=0xd;
                result |= func_ov002_0226f3ec(player,index);
            } else if (!((*(u32 *)(data_ov002_022cf1a8 + offset) >> 17) & 1)) {
                result |= func_ov002_0226ea58(player,index);
                result |= func_ov002_0226f3ec(player,index);
            } else {
                data_ov002_022d008c.error=2;
                result |= func_ov002_0226f3ec(player,index);
            }
            if (func_0203176c(card) && func_ov002_021bd030(player,card) && func_ov002_021c9b68(player)) result |= 0x80;
            if (func_0203141c(card)) {
                if (func_ov002_021fd65c(player,slot,card)) result |= 8;
            }
        }
        }
        break;
    case 3:
        switch (func_0202b824(card)) {
        case 0x16:
            if (func_0202b86c(card) != 5) data_ov002_022d008c.error=5;
            else if (func_ov002_021bd030(player,card)) {
                if (func_ov002_021fd65c(player,slot,card)) result |= 8;
            } else data_ov002_022d008c.error=0xc;
            break;
        case 0x17:
            data_ov002_022d008c.error=0xf;
            if (func_ov002_021fd65c(player,slot,card)) result |= 8;
            break;
        default:
            data_ov002_022d008c.error=6;
            break;
        }
        break;
    }
    if (!func_0202e1e0(card)) {
        if (func_ov002_021b3dec(0,11,0x1407)) result &= ~0x88;
    }
    return result;
}



