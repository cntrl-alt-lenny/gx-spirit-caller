typedef unsigned short u16;
struct Self { u16 a; u16 player:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; };
struct Card { unsigned int id:13; unsigned int rest:19; };
struct Side { char pad[0x260]; struct Card card; char tail[0x604]; };
extern struct State data_ov002_022ce1a8;
extern char data_ov002_022cf09c[];
extern struct Side data_ov002_022cf08c[];
extern int func_0202e1e0(int x);
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021ba500(int idx);
extern int func_ov002_021c97ac(int player, int kind, int extra);
/* The original supplies only two arguments to this four-argument thunk. */
extern int func_ov002_021d8198();
extern void func_ov002_021d86ec(int arg0);
extern int func_ov002_021df618(int arg0, int arg1);
/* The original supplies only three arguments to this four-argument thunk. */
extern int func_ov002_021e1304();
extern void func_ov002_021e2728(int player);
extern int func_ov002_021e277c(int arg0);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
extern void func_ov002_0226af64(int arg0);
int func_ov002_02227d1c(struct Self *self) {
    int player;
    struct Side *side;
    int id;
    int state = data_ov002_022ce1a8.state;
    switch(state) {
    case 128:
        if (*(int *)(data_ov002_022cf09c + (self->player & 1) * 0x868) == 0) return 0;
        if (*(int *)(data_ov002_022cf09c + (self->player & 1) * 0x868) == func_ov002_021ba500(self->player)) return 100;
        return 126;
    case 126:
        func_ov002_021e2a4c(state);
        return 125;
    case 125:
        player = self->player;
        if (*(int *)(data_ov002_022cf09c + (player & 1) * 0x868) != 0) {
            side = &data_ov002_022cf08c[player & 1];
            id = side->card.id;
            func_ov002_021df618(player, id);
            if (func_ov002_021c97ac(player, 13, 0) == 0) func_ov002_021e2728(player);
            func_ov002_021d86ec(player);
            if (func_0202e1e0(id) == 0) {
                func_ov002_021d8198(player, &side->card);
                return 124;
            }
            func_ov002_021e1304(player, 1, 0);
            return 125;
        }
        return 124;
    case 124:
        func_ov002_021e2b6c(state);
        return 0;
    case 100:
        func_ov002_021ae320(self->player, 13);
        return 99;
    case 99:
        func_ov002_0226af64(1 - self->player);
        return 98;
    case 98:
        func_ov002_021e277c(self->player);
        return 0;
    }
    return 0;
}

