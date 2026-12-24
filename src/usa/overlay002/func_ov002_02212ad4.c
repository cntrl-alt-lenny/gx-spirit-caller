typedef unsigned short u16;
typedef struct {
    u16 id;
    u16 side:1;
    u16 pos:5;
    u16 kind:6;
    u16 rest:4;
} Self;

extern int func_ov002_02210014(Self *self, int arg1);
extern void Ov002_QueueRemoveSlotEffect(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_0226b02c(int arg0, int arg1);

int func_ov002_02212ad4(Self *self, int arg1)
{
    if (self->kind == 2)
        return func_ov002_02210014(self, arg1);
    Ov002_QueueRemoveSlotEffect(self->side, self->pos, self->id, 1);
    Ov002_QueueAddSlotEffect(self->side, self->pos, self->id, 5, 1 - self->side);
    func_ov002_0226b02c(self->side, self->pos);
    return 0;
}
