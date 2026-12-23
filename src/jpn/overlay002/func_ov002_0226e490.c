typedef struct { unsigned int id:13; unsigned int rest:19; unsigned int pad[4]; } Slot;
extern char data_ov002_022cf08c[];
extern int func_ov002_0226e37c(int value);
extern int func_ov002_021b3dec(int arg0, int arg1, int arg2);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021c8860(int player, int slot);
extern int func_ov002_021ca5b8(int arg0, int arg1);
extern int func_ov002_021bc538(int arg0);
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b83c(int id);
extern int func_ov002_021c92ec(int a, int b, int bit);
extern int func_ov002_02253600(int self, int arg1, int arg2);

int func_ov002_0226e490(int player, int card) {
    int count = func_ov002_0226e37c(card);
    int flag = func_ov002_021b3dec(player, 11, 0x14a0);
    int i;
    Slot *slot;
    int result;
    if (func_ov002_021ca1d8(player) == 0) return 0;
    if (func_ov002_021ca5b8(player, player) == 0) return 0;
    if (func_ov002_021bc538(player) == 0 && flag == 0) return 0;
    if (flag != 0) {
        slot = (Slot *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x30);
        for (i = 0; i < 5; i++, slot++) {
            if (slot->id != 0) {
                if (card == 0x1466 || card == 0x18b4 || card == 0x19ca) {
                    int value = func_ov002_021c8860(player, i);
                    result = value == func_0202b824(card);
                } else {
                    result = func_ov002_021c92ec(player, i, func_0202b83c(card));
                }
                if (result != 0) {
                    if (--count == 0) return 1;
                }
            }
        }
        return 0;
    } else {
        return func_ov002_02253600(player, card, 0) >= count;
    }
}
