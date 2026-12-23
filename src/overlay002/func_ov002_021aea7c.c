/* Reset the duel configuration, then run the start-up script. */
struct Config { int mode; int first; int player[2]; int turn; char rest[0x218]; };
struct Work { char pad0[0xce4]; int fce4, fce8, fcec, fcf0, fcf4, fcf8, fcfc, fd00, fd04; };
extern struct Config data_ov002_022cd73c;
extern struct Work data_ov002_022d016c;
extern void func_ov002_021ae7b8(void);
extern void func_ov002_021af5a0(char *script);

int func_ov002_021aea7c(char *script) {
    func_ov002_021ae7b8();
    data_ov002_022d016c.fd04 = 3;
    data_ov002_022cd73c.mode = 0;
    data_ov002_022cd73c.first = 0;
    data_ov002_022cd73c.player[data_ov002_022cd73c.first] = 0;
    data_ov002_022cd73c.player[data_ov002_022cd73c.first ^ 1] = 1;
    data_ov002_022cd73c.turn = data_ov002_022cd73c.first;
    data_ov002_022d016c.fcf0 = 9;
    data_ov002_022d016c.fcf4 = 0xffff;
    data_ov002_022d016c.fce4 = data_ov002_022cd73c.mode;
    func_ov002_021af5a0(script);
    return 1;
}
