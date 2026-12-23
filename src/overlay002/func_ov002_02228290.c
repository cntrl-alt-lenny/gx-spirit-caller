typedef unsigned short u16;
struct Entry { char pad0[8]; u16 count; char pad[10]; };
struct Player { char pad[48]; struct Entry cards[11]; char tail[1884]; };
extern struct Player data_ov002_022cf16c[2];
extern char data_ov002_022d016c[];
extern int func_ov002_021b9e00(int arg0, int arg1);
extern void func_ov002_021d91e0(int a, int b, int c);

int func_ov002_02228290(void) {
    int player;
    int j;
    int i;
    for (i = 0; i < 2; i++) {
        player = *(int *)(data_ov002_022d016c + 0xcec) ^ i;
        for (j = 0; j <= 10; j++) {
            if (data_ov002_022cf16c[player & 1].cards[j].count) {
                int v = func_ov002_021b9e00(player, j);
                if (v)
                    func_ov002_021d91e0(player, j, -v);
            }
        }
    }
    return 0;
}
