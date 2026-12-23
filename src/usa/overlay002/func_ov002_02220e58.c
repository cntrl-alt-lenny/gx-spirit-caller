typedef unsigned short u16;
struct Ov002Self { u16 f0; u16 b0 : 1; };
struct Slot { unsigned int id:13; unsigned int rest:19; u16 pad34; u16 f36; u16 f38; char pad[10]; };
struct Row { char pad[0x30]; struct Slot slots[5]; };
extern char data_ov002_022cf08c[];
extern int func_ov002_021d5918(struct Ov002Self *, int, int, int, u16, u16);
extern int func_ov002_021d630c(struct Ov002Self *, int, int, int);
extern int func_ov002_021d6718(struct Ov002Self *, int, int, int, int);
extern void func_ov002_021e267c(int side, int, int, int);
int func_ov002_02220e58(struct Ov002Self *self) {
    unsigned int id;
    int i;
    int player;
    struct Row *row;
    for (i=0; i<5; i++) {
        player = 1-self->b0;
        row = (struct Row *)(data_ov002_022cf08c + (player&1)*0x868);
        id = row->slots[i].id;
        if (id != 0) {
            if (row->slots[i].f36 != 0) {
                func_ov002_021d6718(self, player, i, row->slots[i].f38 == 0, 2);
            } else if (row->slots[i].f38 == 0) {
                func_ov002_021d630c(self, player, i, 2);
            }
            func_ov002_021d5918(self, 1-self->b0, i, self->f0, 3, 500);
        }
    }
    func_ov002_021e267c(1-self->b0, self->f0, 1, 0);
    return 0;
}








