typedef unsigned short u16;
typedef unsigned char u8;
struct S {
    u16 id;
    u16 player:1;
    u16 slot:5;
    u16 pad:6;
    u16 kind:2;
    u16 rest:2;
    u16 pad4:6;
    u16 index:9;
    u16 top:1;
};
extern int Ov002_FindCard(int index);
extern void Ov002_QueueRemoveSlotEffect(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern void Ov002_QueueSetSlotFlag(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_CountFittingSlots(void *self);
extern char data_ov002_022cf0c4[];
int func_ov002_021f4de0(struct S *self) {
    if (self->kind != 2) {
        unsigned int r = Ov002_FindCard(self->index);
        if ((u8)r == self->player && (u8)((u16)r >> 8) == self->slot) {
            if ((u16)(r >> 16) != 0xffff && *(u16 *)(data_ov002_022cf0c4 + (self->player & 1) * 0x868 + self->slot * 20) != 0) {
                Ov002_QueueSetSlotFlag(self->player, self->slot, 5, 1);
                Ov002_QueueRemoveSlotEffect(self->player, self->slot, 0x1174, 1);
            }
            Ov002_QueueCardActivation(self->player, self->slot, self->index);
            return 1;
        }
        if (self->id == 0x1a90 && Ov002_CountFittingSlots(self)) {
            Ov002_QueueCardActivation(self->player, self->slot, self->index);
            return 1;
        }
        return -1;
    }
    Ov002_QueueCardActivation(self->player, self->slot, self->index);
    return 1;
}

