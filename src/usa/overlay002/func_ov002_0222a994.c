typedef unsigned short u16;
typedef unsigned char u8;
struct Node; struct node; struct Ov002Self;
struct Self { u16 id; u16 player:1; u16 rest:15; u16 pad[3]; u16 card; u16 value; };
struct Row { unsigned id:13; unsigned rest:19; u16 pad; u16 state; u16 active; char tail[10]; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int Ov002_CountMonstersInGrave(int self);
extern int Ov002_GetSlotDefense(int a, int b);
extern int Ov002_GetSlotAttack(int a, int b);
extern int func_ov002_021d5918(struct Ov002Self *arg0, int arg1,
                               int arg2, u16 arg3, u16 arg4, u16 arg5);
extern int Card_IsToken(int unused0);
extern int Card_GetAttack(int unused0);
extern int Ov002_CountInGrave(int side, int id);
int func_ov002_0222a994(struct Self *self) {
    int side, index, i, off, value;
    int packed;
    if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
    packed = Ov002_GetTargetSlot((struct node *)self, 0);
    side = (u8)packed;
    index = (u8)((u16)packed >> 8);
    if (func_ov002_02257564((int)self, side, index) != 0) {
    value = 0;
    switch (self->id) {
    case 0x1492: value = Ov002_CountMonstersInGrave(self->player) * 100; break;
    case 0x14be: value = self->value; break;
    case 0x1511: value = 1 - self->player; break;
    case 0x16ce:
        value = Ov002_GetSlotDefense(side, index);
        if (value >= 65535) value = 65535;
        break;
    case 0x16e3:
        value = *(int *)(data_ov002_022cf098 + ((1 - self->player) & 1) * 0x868) * 200;
        break;
    case 0x1890:
        for (i = 0, off = 0; i <= 4; i++, off += 20) {
            if (i != index) {
                char *p = data_ov002_022cf08c + (self->player & 1) * 0x868;
                if (((struct Row *)(p + 0x30 + off))->id && *(u16 *)(p + 0x38 + off) && !*(u16 *)(p + 0x36 + off)) {
                    value += Ov002_GetSlotAttack(self->player, i);
                    func_ov002_021d5918((struct Ov002Self *)self, self->player, i, self->id, 2, 1);
                }
            }
        }
        if (value >= 65535) value = 65535;
        break;
    case 0x18ca:
        if (Card_IsToken(self->card) == 0) value = Card_GetAttack(self->card);
        break;
    case 0x19ab: value = (Ov002_GetSlotAttack(side, index) + 1) >> 1; break;
    case 0x19b4: value = Ov002_CountInGrave(self->player, 0x19a7) * 400; break;
    }
    func_ov002_021d5918((struct Ov002Self *)self, side, index, self->id, 2, (u16)value);
    } }
    return 0;
}
