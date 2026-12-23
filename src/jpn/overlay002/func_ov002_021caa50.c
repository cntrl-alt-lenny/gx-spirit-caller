typedef unsigned int u32;
typedef struct { unsigned short flags, slot; char pad[0x808]; int active, phase; } State;
typedef struct { unsigned int id:13; unsigned int bit:1; unsigned int rest:8; unsigned int value:8; unsigned int top:2; int other[4]; } Card;
typedef struct { char pad[0x30]; Card cards[5]; char tail[0x7d4]; } Player;
extern State data_ov002_022ce870;
extern char data_ov002_022cf08c[];
extern int data_ov002_022cd314[];
extern int func_ov002_021b9dec(int player, int slot);
extern void func_ov002_021c9a4c(int arg0, int arg1, int arg2);
extern void func_ov002_021c9a10(int bit, int set);
extern int func_ov002_0229acd0(int code, ...);
extern int func_ov002_0229c6e8(int arg);
void func_ov002_021caa50(void) {
    int i;
    int slot;
    u32 p;
    int other;
    int player;
    player = (data_ov002_022ce870.flags & 0x8000) != 0;
    slot = data_ov002_022ce870.slot;
    if (data_ov002_022ce870.phase == 0) {
        p = (u32)(data_ov002_022cf08c + (player & 1) * 0x868);
        data_ov002_022cd314[2] = 1;
        data_ov002_022cd314[0] = player;
        other = 1 - player;
        data_ov002_022cd314[1] = other;
        data_ov002_022cd314[7] = slot;
        data_ov002_022cd314[8] = 5;
        data_ov002_022cd314[10] = ((Player *)p)->cards[slot].value * 2 + ((Player *)p)->cards[slot].bit;
        data_ov002_022cd314[9] = 0;
        for (i = 0; i <= 4; i++, p += 0x14) {
            if (i != slot) {
                if (func_ov002_021b9dec(player, i) == 0x1a79) ((Player *)p)->cards[0].other[2] = 0;
            }
        }
        func_ov002_021c9a4c(player, 0x12, 1);
        func_ov002_021c9a10(1, 1);
        func_ov002_0229acd0(0xb, slot, other, 5);
        data_ov002_022ce870.phase++;
    }
    if (func_ov002_0229c6e8(0xb) == 0) data_ov002_022ce870.active = 0;
}




