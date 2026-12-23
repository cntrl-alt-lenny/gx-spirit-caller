typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    void *obj0;
    void *obj4;
    void *objs[2];
    u8 pad10[0xc];
    u8 mode;
} Work;

typedef struct {
    u16 v;
    u16 pad;
} Coord;

extern Work *data_ov004_02293c44;
extern u8 data_ov004_022099a4[][2];
extern u8 data_ov004_0220998c[][2];
extern Coord data_ov004_02209a0c[][2];
extern Coord data_ov004_02209a0e[][2];

extern void *func_ov004_021fe478(void *obj, int idx);
extern void func_ov004_021fe828(int screen, int id, void *dst);
extern void func_ov004_021fe224(void *obj, int idx, int x, int y);
extern void func_ov004_021fe1b0(void *obj, int idx, int prio);

void func_ov004_021fa208(int i)
{
    func_ov004_021fe828(0, data_ov004_022099a4[data_ov004_02293c44->mode][i] + 1,
                        func_ov004_021fe478(data_ov004_02293c44->objs[i], 0));
    func_ov004_021fe224(data_ov004_02293c44->objs[i], -1,
                        data_ov004_02209a0c[data_ov004_02293c44->mode][data_ov004_0220998c[data_ov004_02293c44->mode][i]].v,
                        data_ov004_02209a0e[data_ov004_02293c44->mode][data_ov004_0220998c[data_ov004_02293c44->mode][i]].v);
    func_ov004_021fe1b0(data_ov004_02293c44->objs[i], -1, 0);
}
