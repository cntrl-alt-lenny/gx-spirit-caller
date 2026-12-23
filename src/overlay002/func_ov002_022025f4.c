struct Self {
    char pad[0x14];
    unsigned int low : 9;
    unsigned int player : 1;
    unsigned int slot : 4;
    unsigned int rest : 18;
};
struct Entry { unsigned int id : 13; unsigned int rest : 19; char pad[16]; };
struct Player { char pad[48]; struct Entry cards[5]; char tail[2004]; };
struct Stat { unsigned short v; char pad[18]; };
struct PlayerStat { struct Stat s[5]; char tail[0x868 - 100]; };

extern struct Player data_ov002_022cf16c[];
extern struct PlayerStat data_ov002_022cf1a4[];
extern int func_ov002_021c8470(int a, int b);

int func_ov002_022025f4(struct Self *self) {
    int player = self->player;
    int slot = self->slot;
    if (data_ov002_022cf16c[player & 1].cards[slot].id == 0)
        return 0;
    if (data_ov002_022cf1a4[player & 1].s[slot].v == 0)
        return 0;
    return func_ov002_021c8470(player, slot) <= 0x578;
}
