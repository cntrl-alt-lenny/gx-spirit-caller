typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u16 id; u16 bit0:1; u16 rest:15; u16 pad[4]; u16 count; } Self;
extern struct { char pad[0x5b4]; int state; } data_ov002_022ce1a8;
extern struct { char pad[0xd44]; u32 count; } data_ov002_022d008c;
extern int func_ov002_021f4994(Self *self, int arg);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern u32 *func_ov002_021aff6c(int id);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int arg0, void *arg1, int arg2);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_CountFittingSlots(void *self);
int func_ov002_021fa68c(Self *self, int arg) {
    u32 i;
    int result, value;
    switch (data_ov002_022ce1a8.state) {
    case 0: case 1: case 2:
        result = func_ov002_021f4994(self, arg);
        if (result != 1) return result;
        data_ov002_022ce1a8.state = 5;
        return 0;
    case 5:
        func_ov002_021ae320(self->bit0, 0x56);
        data_ov002_022ce1a8.state++;
        return 0;
    case 6:
        value = Ov002_CountFittingSlots(self);
        Ov002_OpenCardList(self->bit0, ((value < 5 ? value : 5) < 0x20 ? (value < 5 ? value : 5) : 0x20) + 0x27, self->id, 0);
        data_ov002_022ce1a8.state++;
        return 0;
    case 7:
        func_ov002_021e2a4c();
        for (i = 0; i < data_ov002_022d008c.count; i++) {
            Ov002_QueueRemoveFromPlayByGraveCopy(self->bit0, func_ov002_021aff6c(i + 1), 0);
        }
        func_ov002_021e2b6c();
        self->count = data_ov002_022d008c.count;
        return 1;
    default: return 1;
    }
}


