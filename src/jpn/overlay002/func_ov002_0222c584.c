typedef unsigned short u16;
struct Self { u16 id; u16 side:1; u16 rest:15; };
struct Card { unsigned int id:13; unsigned int flag:1; unsigned int rest:18; };
struct State { char pad[0x5a8]; int state; };
struct Row { char pad[0x260]; struct Card card; char tail[0x604]; };
extern struct State data_ov002_022ce1a8;
extern char data_ov002_022cf09c[];
extern struct Row data_ov002_022cf08c[];
extern int func_0202e1e0(int x);
extern int func_02030584(int arg);
extern void func_ov002_021ae320(int a,int b);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021c97ac(int player,int kind,int extra);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021ca360(int arg0,int arg1);
extern void func_ov002_021d86ec(int arg0);
extern int func_ov002_021df618(int arg0,int arg1);
/* Original caller supplies r0-r2; the thunk replaces r3. */
extern int func_ov002_021e1304();
extern void func_ov002_021e2728(int player);
extern int func_ov002_021e277c(int arg0);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
extern int func_ov002_022535a4(int ctx,int card_id,int arg2);
extern void func_ov002_0226af64(int arg0);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_0222c584(struct Self *self) {
    int state = data_ov002_022ce1a8.state;
    switch (state) {
    case 0x80:
        if (*(int *)(data_ov002_022cf09c + (self->side & 1) * 0x868) == 0) return 0;
        return func_ov002_022535a4(self->side, self->id, 0) ? 0x7e : 0x64;
    case 0x7e:
        func_ov002_021e2a4c(state);
        return 0x7d;
    case 0x7d: {
        struct Row *row;
        unsigned int flag;
        int side = self->side;
        unsigned int id;
        int off = (side & 1) * 0x868;
        if (*(int *)(data_ov002_022cf09c + off) != 0) {
            row = &data_ov002_022cf08c[side & 1];
            id = row->card.id;
            flag = row->card.flag;
            func_ov002_021df618(side, id);
            if (func_ov002_021c97ac(side, 0xd, 0) == 0) func_ov002_021e2728(side);
            func_ov002_021d86ec(side);
            if (func_0202e1e0(id) != 0 && func_02030584(id) != 0) {
                if (func_ov002_021bc538(self->side) != 0 && func_ov002_021ca1d8(self->side) != 0 && func_ov002_021ca360(self->side,id) != 0) {
                    func_ov002_0227acc8(flag, &row->card, 1, 0);
                } else {
                    func_ov002_021e1304(side,1,0);
                }
            } else {
                func_ov002_021e1304(side,1,0);
                return 0x7d;
            }
        }
        return 0x7c;
    }
    case 0x7c: func_ov002_021e2b6c(state); return 0;
    case 0x64: func_ov002_021ae320(self->side,0xd); return 0x63;
    case 0x63: func_ov002_0226af64(1-self->side); return 0x62;
    case 0x62: func_ov002_021e277c(self->side); return 0;
    default: return 0;
    }
}




