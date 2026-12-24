extern struct { char _pad0[4]; int f4; } data_ov002_022cd65c;
extern struct { char _pad0[0xd04]; int fd04; } data_ov002_022d008c;
extern int Ov002_CountCardsInArea(unsigned int side, int kind);

int func_ov002_022590fc(int a, int b)
{
    if (Ov002_CountCardsInArea(a, b) != 0) {
        switch (b) {
        case 13:
            if (data_ov002_022d008c.fd04 == 3) {
                return 2;
            }
            break;
        case 12:
            if (data_ov002_022d008c.fd04 == 3) {
                return 2;
            }
            if (a == data_ov002_022cd65c.f4) {
                return 2;
            }
            break;
        case 14:
        case 15:
            return 2;
        }
    }
    return 0;
}
