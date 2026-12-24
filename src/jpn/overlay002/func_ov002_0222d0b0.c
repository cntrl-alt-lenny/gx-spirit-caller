typedef unsigned short u16;
struct Node0223def4 {
    u16 id;
    u16 player : 1;
    u16 rest : 15;
    u16 f4;
    u16 low : 8;
    u16 kind : 8;
    u16 arr8[5];
    u16 f18;
};
extern int Ov002_GetTargetCopy(struct Node0223def4 *self, int idx);
extern int Ov002_FindInGrave(int player, int id);
extern int Ov002_QueueMoveCopyGraveToDeck(int player, int id, int flag);
int func_ov002_0222d0b0(struct Node0223def4 *self) {
    int id;
    if (self->kind == 1) {
        id = Ov002_GetTargetCopy(self, 0);
        if (Ov002_FindInGrave(self->player, id) >= 0) {
            switch (self->id) {
            case 0x16d5:
                Ov002_QueueMoveCopyGraveToDeck(self->player, id, 0);
                break;
            default:
                Ov002_QueueMoveCopyGraveToDeck(self->player, id, 1);
            }
        }
    }
    return 0;
}


