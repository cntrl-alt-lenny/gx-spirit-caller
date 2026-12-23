typedef unsigned short u16;
typedef struct { unsigned int id:13; unsigned int b:1; unsigned int mid:8; unsigned int c:8; unsigned int top:2; } Card;
typedef struct { char pad0[0x30]; struct { Card c; int pad[4]; } slot[5]; char pad1[0x384]; Card extra[1]; char tail[0x44c]; } Side;
extern Side data_ov002_022cf08c[];
extern struct { char pad0[0x48c]; u16 *cur; int unknown490; unsigned int start; u16 q[0x80]; char pad1[0x114]; unsigned int count; } data_ov002_022ce1a8;
extern int func_ov002_021b9dec(int a, int b);
extern int func_ov002_021bd630(int a, int b);
extern int func_ov002_0223b5fc(int a, int b, int c);
extern int func_ov002_021c1c48(int a, int b, int c);
extern int func_ov002_021c2250(int self, int arg1, int unused2);
extern int func_ov002_021bd77c(int a, int b);
extern int func_ov002_0223b4dc(int a, int b);
extern int func_ov002_021bc5e4(int a);
extern int func_ov002_021bc1a8(int a, int b);
int func_ov002_0223c63c(int player, int kind, int idx) {
    int r4;
    int n;
    Card *w;
    int id; int i; unsigned int start; unsigned int cnt;
    n = kind + idx;
    if (n <= 4) {
        if (func_ov002_021b9dec(player, n) == 0) return 0;
        w = &data_ov002_022cf08c[player & 1].slot[n].c;
        r4 = w->c * 2 + w->b;
        if (func_ov002_021bd630(player, n) != 0) return 0;
        if (func_ov002_0223b5fc(player, n, 0) == 0) return 0;
        if (func_ov002_021c1c48(player, n, 0) != 0) return 0;
        if (func_ov002_021c2250(player, n, *data_ov002_022ce1a8.cur) == 0) return 0;
    } else if (kind == 14) {
        w = &data_ov002_022cf08c[player & 1].extra[idx];
        id = w->id;
        r4 = w->c * 2 + w->b;
        if (func_ov002_021bd77c(id, r4) != 0) return 0;
        if (func_ov002_0223b4dc(id, 0) == 0) return 0;
    } else {
        return 0;
    }
    cnt = data_ov002_022ce1a8.count;
    i = 0;
    if (i < cnt) {
        start = data_ov002_022ce1a8.start;
        do {
            if (r4 == data_ov002_022ce1a8.q[(start + i) & 0x7f]) return 0;
            i++;
        } while (i < cnt);
    }
    if (func_ov002_021bc5e4(player) < 0 && data_ov002_022ce1a8.count == 0) {
        if (n > 4) return 0;
        if (func_ov002_021bc1a8(player, n) == 0) return 0;
    }
    return 0x800;
}


