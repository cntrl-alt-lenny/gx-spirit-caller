typedef unsigned short u16;
typedef unsigned int u32;
struct Self { u16 id; u16 side:1; u16 index:5; u16 rest:10; };
struct State { char pad[0x5a8]; int state; int selected; };
struct Slot { u32 id:13; u32 flag:1; u32 pad:8; u32 sub:8; u32 end:2; };
struct Player { char pad[0x120]; struct Slot slots[466]; };
extern struct State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];
extern char data_ov002_022d008c[];
extern char data_ov002_022d0d8c[];
extern struct Player data_ov002_022cf08c[];
extern int func_ov002_022574ac(void *arg0, int arg1);
extern int func_ov002_022106c4(int a, int b, int c);
extern void func_ov002_022903f0(int a, int b, int (*c)(int,int,int));
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_02259204(int arg0);
extern int func_ov002_0225930c(void);
extern int func_ov002_021e269c(int arg0, int arg1);
extern void func_ov002_0226b168(int player, int slot);
extern void func_ov002_021d7b2c(void *a, void *b, void *c);
extern int func_ov002_021d5bb4(int arg0, int arg1, int arg2);
extern int func_ov002_021d597c(int arg0, int arg1, int arg2, int arg3);
int func_ov002_02231f14(struct Self *self, int arg1) {
    int selected, mode, value;
    struct Slot *slot;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_022574ac(self, arg1) == 0) return 0;
        if (data_ov002_022cd664[self->side] == 1) {
            func_ov002_022903f0(self->side, self->id, func_ov002_022106c4);
        } else {
            func_ov002_021ae320(self->side, 0x49);
            func_ov002_02259204((int)func_ov002_022106c4);
        }
        return 0x7f;
    case 0x7f:
        if (func_ov002_0225930c() == 0) return 0x80;
        selected = *(int *)(data_ov002_022d008c + 0xd78);
        data_ov002_022ce1a8.selected = selected;
        slot = &data_ov002_022cf08c[self->side & 1].slots[selected];
        func_ov002_021e269c(self->side, slot->sub * 2 + slot->flag);
        return 0x7e;
    case 0x7e:
        func_ov002_0226b168(self->side, self->index);
        return 0x7d;
    case 0x7d:
        mode = *(u16 *)(data_ov002_022d0d8c + 0xb0);
        if (mode == 1) {
            func_ov002_021d7b2c(self->side, &data_ov002_022cf08c[self->side & 1].slots[data_ov002_022ce1a8.selected], 0);
        } else {
            slot = &data_ov002_022cf08c[self->side & 1].slots[data_ov002_022ce1a8.selected];
            value = slot->sub * 2 + slot->flag;
            func_ov002_021d5bb4(value, self->id, 1);
            func_ov002_021d597c(value, self->id, 1, (u16)mode);
        }
        return 0;
    }
    return 0;
}
