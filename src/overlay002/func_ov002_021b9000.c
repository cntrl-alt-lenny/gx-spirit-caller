struct Entry { unsigned id:13; unsigned rest:19; char pad[16]; };
struct Player { char pad[48]; struct Entry cards[5]; char tail[2004]; };
struct FlagEntry { unsigned int flags; char pad[16]; };
struct FlagPlayer { struct FlagEntry cards[5]; char tail[2052]; };
extern struct Player data_ov002_022cf16c[];
extern struct FlagPlayer data_ov002_022cf1ac[];
extern int func_0202e270(int id);

int func_ov002_021b9000(int player, int slot) {
    int id = data_ov002_022cf16c[player & 1].cards[slot].id;

    switch (id) {
    case 0x1636:
    case 0x172f:
    case 0x1809:
    case 0x1aca:
        return (data_ov002_022cf1ac[player & 1].cards[slot].flags >> 10) & 1;
    }
    return func_0202e270(id);
}
