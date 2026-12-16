struct Obj {
    unsigned short pad0;
    unsigned short player : 1;
    unsigned short pad2 : 15;
    unsigned short pad4 : 6;
    unsigned short value : 9;
    unsigned short pad5 : 1;
};
struct Slot {
    unsigned int id : 13;
    unsigned int low : 1;
    unsigned int pad : 8;
    unsigned int high : 8;
    unsigned int rest : 2;
    char padding[16];
};
struct Player {
    char header[0x30];
    struct Slot slots[100];
    char tail[104];
};
extern struct Player data_ov002_022cf16c[];

int func_ov002_021f1fe8(struct Obj *self, int player, int idx)
{
    if (player == self->player && idx == 10)
        return 0;
    if (data_ov002_022cf16c[player & 1].slots[idx].id == 0)
        return 0;
    return self->value != data_ov002_022cf16c[player & 1].slots[idx].low + (data_ov002_022cf16c[player & 1].slots[idx].high << 1);
}
