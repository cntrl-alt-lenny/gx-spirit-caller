struct Ov002Ent {
    unsigned short id;
    unsigned short bit : 1;
    unsigned short rest : 15;
    unsigned short pad[4];
    unsigned short mode;
};

extern char data_ov002_022d008c[];
extern void Ov002_AddPlayerEffect(int player, unsigned short b, unsigned short c, int d);

int Ov002_ResolvePenaltyGame(struct Ov002Ent *p)
{
    switch (p->mode) {
    case 1: {
        unsigned int bit = p->bit;
        unsigned int cur = *(unsigned int *)(data_ov002_022d008c + 0xcec);
        unsigned char v = (bit != cur) + 1;
        Ov002_AddPlayerEffect(1 - bit, p->id, (unsigned short)((v << 4) | 1), 0);
        break;
    }
    case 2:
        Ov002_AddPlayerEffect(1 - p->bit, p->id, 1, 1);
        break;
    }
    return 0;
}
