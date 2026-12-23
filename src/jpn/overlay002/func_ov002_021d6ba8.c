struct Ov002Self { unsigned short f0; unsigned short b0 : 1; };
typedef struct { unsigned short f0; unsigned short flag0 : 1; unsigned short field : 5; unsigned short : 10; } Card021c1e44;
struct slot { unsigned int id : 13; char pad[16]; };
struct side { char hdr[0x30]; struct slot rows[1]; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0c2[];
extern int func_0202e2a4(int unused0);
extern int func_ov002_021c9ccc(int player);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int func_ov002_021d630c(struct Ov002Self *self, int arg1, int arg2, int arg3);
extern int func_ov002_021d6718(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
void func_ov002_021d6ba8(struct Ov002Self *self, int player, int idx) {
    int off = (player & 1) * 0x868;
    int roff = idx * 20;
    int flag = func_0202e2a4(((struct side *)(data_ov002_022cf08c + off))->rows[idx].id) == 0;
    if (func_ov002_021c9ccc(self->b0) == 0) return;
    if (func_ov002_021c1d64((Card021c1e44 *)self, player, idx) != 0) return;
    if (flag && *(unsigned short *)(data_ov002_022cf0c4 + off + roff) != 0) {
        if (*(unsigned short *)(data_ov002_022cf0c2 + off + roff) != 0) {
            func_ov002_021d630c(self, player, idx, 0);
        } else {
            func_ov002_021d6718(self, player, idx, 1, 0);
        }
    } else {
        if (*(unsigned short *)(data_ov002_022cf0c2 + off + roff) == 0)
            func_ov002_021d6718(self, player, idx, 0, 0);
    }
}

