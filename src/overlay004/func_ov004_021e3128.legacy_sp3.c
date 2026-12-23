typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    int words[2];
} Entry;

typedef struct {
    char pad0[8];
    Entry *entries;
} Table;

typedef struct {
    Table *tables[4];
    int unk_10;
    u16 counter;
    signed char unk_16;
    u8 type;
} State;

typedef struct {
    u16 x;
    u16 y;
} Pos;

extern State *data_ov004_02293ac8;
extern Pos data_ov004_02208f68;
extern u8 data_ov004_02208f70[];
extern u8 data_ov004_02208f80[][2];

extern Entry *func_ov004_021fe478(Table *table, int index);
extern void func_ov004_021fe828(int screen, int index, void *dst);
extern void func_ov004_021fe1b0(Table *table, int index, int mode);
extern void func_ov004_021e3574(int value);
extern void func_ov004_02200aac(int a, void *task);

static inline void LoadImage(Table *table, int image)
{
    func_ov004_021fe828(0, image, func_ov004_021fe478(table, 0));
}

void func_ov004_021e3128(void *task)
{
    int count;
    int i;

    data_ov004_02293ac8->counter++;
    if (data_ov004_02293ac8->counter < 0x10) {
        return;
    }
    count = data_ov004_02208f70[data_ov004_02293ac8->type];
    for (i = 0; i < count; i++) {
        LoadImage(data_ov004_02293ac8->tables[i], data_ov004_02208f80[data_ov004_02293ac8->type][i]);
        func_ov004_021fe1b0(data_ov004_02293ac8->tables[i], -1, 1);
    }
    func_ov004_021e3574(data_ov004_02208f68.y);
    data_ov004_02293ac8->counter = 0;
    data_ov004_02293ac8->unk_16 = -1;
    if (data_ov004_02293ac8->unk_10 != 0) {
        data_ov004_02293ac8->unk_10 = 0;
        func_ov004_02200aac(0, task);
    }
}
