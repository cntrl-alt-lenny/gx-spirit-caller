extern char data_ov002_022cf16c[];

struct Ov002Slot0 { unsigned int id : 13; char _pad[16]; };

int Ov002_CountMonstersByFace(int side, int val) {
    int i;
    int count = 0;
    struct Ov002Slot0 *p;
    char *row = data_ov002_022cf16c + (side & 1) * 0x868;
    p = (struct Ov002Slot0 *)(row + 0x30);
    for (i = 0; i < 5; i++, p++, row += 0x14) {
        if (p->id) {
            unsigned short f8 = *(unsigned short *)(row + 0x38);
            if (val == f8) count++;
        }
    }
    return count;
}
