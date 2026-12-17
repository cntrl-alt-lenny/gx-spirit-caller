typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 rest:15; };
struct Card { unsigned id:13; unsigned rest:19; unsigned extra; u16 status; char pad[10]; };
struct Player { char pad[48]; struct Card cards[5]; char tail[2004]; };
extern struct Player data_ov002_022cf16c[];
extern int func_ov002_021bc8c8(int self, int player, int slot);
/* Declared with int parameters, as in func_ov002_021bd200.c: the unsigned
 * parameters of its definition give this caller different code. */
extern int func_ov002_021c92fc(int a, int b);
extern unsigned int func_ov002_021b4618(unsigned int x);
int func_ov002_0220a218(struct Self *self) {
    int player;
    int slot;
    int mask = 0;
    int count = 0;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 4; slot++) {
            if (func_ov002_021bc8c8(self->player, player, slot)) {
                if (self->player == player || data_ov002_022cf16c[player & 1].cards[slot].status != 0) {
                    int bits = func_ov002_021c92fc(player, slot);
                    if ((int)func_ov002_021b4618(bits) > 1) count++;
                    else mask |= bits;
                }
            }
        }
    }
    return count + (int)func_ov002_021b4618(mask & 0x78) >= 4;
}
