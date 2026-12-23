typedef struct {
    unsigned short x;
    unsigned short y;
} Pair;

typedef struct {
    char pad0[0x12];
    unsigned short unk12;
    char pad14[5];
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
} Data_02293c28;

extern Data_02293c28 *data_ov004_02293c28;
extern unsigned char data_ov004_02209884[];

extern int func_ov004_021ffae8(Pair *out);
extern void func_ov004_021f7314(int value);

void func_ov004_021f7508(void) {
    Pair pos;
    int value;
    int size;

    func_ov004_021ffae8(&pos);
    size = data_ov004_02209884[data_ov004_02293c28->unk1b];
    value = pos.y - data_ov004_02293c28->unk12 - ((unsigned int)size >> 1);
    if (value < 0) {
        value = 0;
    } else if (value >= data_ov004_02293c28->unk19 - size) {
        value = data_ov004_02293c28->unk19 - size;
    }
    func_ov004_021f7314(value);
    data_ov004_02293c28->unk1d = 3;
}
