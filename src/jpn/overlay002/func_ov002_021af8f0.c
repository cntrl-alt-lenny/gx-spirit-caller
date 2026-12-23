extern struct { int player; int phase; int result; } data_ov002_022cdb98;
extern unsigned short data_ov002_022cdba8[];
extern unsigned short data_ov002_022cdfa8[];
extern int data_ov002_022cd664[];
extern int func_ov002_021afa10(void);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern int func_ov002_02280594(int a, int b, int c);
extern int func_ov002_02280604(int arg0, int arg1, int arg2, int limit);
extern int func_ov002_02280684(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_0228072c(int player, int id);
extern int func_ov002_0229acd0(int command, ...);
extern void *func_ov002_0229cc4c(void *dst, int size);

void func_ov002_021af8f0(int player, int phase, int card, int arg) {
    data_ov002_022cdb98.player = player;
    data_ov002_022cdb98.phase = phase;
    data_ov002_022cdb98.result = 0;
    func_ov002_0229cc4c(data_ov002_022cdba8, 0x200);
    func_ov002_0229cc4c(data_ov002_022cdfa8, 0x100);
    func_ov002_022535a4(player, card, arg);
    if (phase >= 6 && data_ov002_022cd664[player] == 1) {
        if (phase == 6 || phase == 0x4a) {
            func_ov002_02280594(player, card, arg);
        } else if (phase > 6 && phase <= 0x26) {
            func_ov002_02280604(player, card, arg, func_ov002_021afa10());
        } else if (phase > 0x27 && phase <= 0x48) {
            func_ov002_02280684(player, card, arg, func_ov002_021afa10());
        } else if (phase >= 0x4b) {
            func_ov002_0228072c(player, card);
        }
    } else {
        func_ov002_0229acd0(0x32, player, phase, 0);
    }
}
