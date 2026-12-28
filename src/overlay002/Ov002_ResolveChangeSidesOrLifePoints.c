typedef unsigned short u16;
typedef struct {
    u16 id;
    u16 side:1;
    u16 pos:5;
    u16 kind:6;
    u16 rest:4;
} Self;

struct Ov002Effect;
extern int Ov002_ResolveLifePointChanges(Self *effect, struct Ov002Effect *arg1);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_RequestChangeControl(int player, int slot);

int Ov002_ResolveChangeSidesOrLifePoints(Self *self, struct Ov002Effect *arg1)
{
    if (self->kind == 2)
        return Ov002_ResolveLifePointChanges(self, arg1);
    Ov002_QueueRemoveSlotEffect(self->side, self->pos, self->id, 1);
    Ov002_QueueAddSlotEffect(self->side, self->pos, self->id, 5, 1 - self->side);
    Ov002_RequestChangeControl(self->side, self->pos);
    return 0;
}
