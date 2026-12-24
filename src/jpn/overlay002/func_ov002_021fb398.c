typedef unsigned int u32;
typedef signed int s32;
struct Self {
    unsigned short f0;
    unsigned short bit : 1;
    unsigned short pad : 15;
    unsigned short pad4 : 6;
    unsigned short id : 9;
    unsigned short pad5 : 1;
};
struct State { char pad[0x5b4]; int step; };
struct Result { char pad[0xd70]; void *slot; int pad2; int index; };
extern struct State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];
extern struct Result data_ov002_022d008c;
extern void func_ov002_021ae320(int a, int b);
extern s32 Ov002_FindInHand(u32 a, u32 b);
extern void func_ov002_021d7b50(void *arg0, int arg1);
extern int func_ov002_022106c4(int a, int b, int c);
extern void func_ov002_02259204(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AiPickTarget(int a, int b, int (*callback)(int,int,int));

int func_ov002_021fb398(struct Self *self) {
    int index;
    switch (data_ov002_022ce1a8.step) {
    case 0:
        index = Ov002_FindInHand(self->bit, self->id);
        if (index >= 0)
            func_ov002_021d7b50((void *)self->bit, index);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        func_ov002_021ae320(self->bit, 0x3a);
        if (data_ov002_022cd664[self->bit] == 1)
            Ov002_AiPickTarget(self->bit, 2, func_ov002_022106c4);
        else
            func_ov002_02259204((int)func_ov002_022106c4);
        data_ov002_022ce1a8.step++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked() != 0) {
            func_ov002_021d7b50(data_ov002_022d008c.slot, data_ov002_022d008c.index);
            return 1;
        }
        data_ov002_022ce1a8.step--;
        return 0;
    }
    return 0;
}
