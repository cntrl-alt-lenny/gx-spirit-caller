typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u16 id;
    u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1;
    u16 pad:6, index:9, last:1;
    u16 extra[7];
    u32 value;
} Card;
struct Slot { u32 id:13, flag:1, pad:8, value:8, rest:2; char tail[16]; };
struct Field { char pad[0x30]; struct Slot cards[12]; char tail[0x748]; };
typedef struct { u16 id; char pad[18]; } Entry;
typedef struct { Entry entries[107]; char pad[12]; } Player;
extern struct Field data_ov002_022cf16c[];
extern Player data_ov002_022cf1a4[];
extern int func_ov002_021b9ecc(int player, int idx);
extern int func_ov002_021fc1a0(Card *self, Card *other);
extern int func_ov002_021fc3e8(Card *self, Card *other);
int func_ov002_021fbf74(int player, int side, int zone, Card *other) {
    Card card;
    int *z = (int *)&card;
    int id;
    z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
    id = func_ov002_021b9ecc(side, zone);
    if (id == 0) return 0;
    card.side = (u16)side;
    card.zone = (u16)zone;
    card.id = id;
    card.flip = (u16)(player != side);
    card.index = (u16)(data_ov002_022cf16c[side & 1].cards[zone].flag +
                       (data_ov002_022cf16c[side & 1].cards[zone].value << 1));
    if (data_ov002_022cf1a4[side & 1].entries[zone].id != 0)
        return func_ov002_021fc1a0(&card, other);
    return func_ov002_021fc3e8(&card, other);
}
