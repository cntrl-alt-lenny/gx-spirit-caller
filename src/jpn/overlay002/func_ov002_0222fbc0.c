struct Self { unsigned short f0; unsigned short player:1; unsigned short idx:5; unsigned short rest:10; };
struct State { int player; int other; int pad[5]; int idx; int otheridx; };
extern struct State data_ov002_022cd314;
extern int data_ov002_022cd664[];
extern unsigned char data_ov002_022ce1a8[];
extern unsigned char data_ov002_022d008c[];
extern unsigned char data_ov002_022d0d8c[];
extern int func_ov002_021ae584(int x);
extern unsigned int func_ov002_021afff0(unsigned int x);
extern int func_ov002_021de3c0(int arg0, int arg1, int arg2);
extern void func_ov002_0226b13c(int arg0, int arg1, int arg2, int arg3);
int func_ov002_0222fbc0(int self) {
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (data_ov002_022cd664[((struct Self *)self)->player] == 1) {
            *(int *)(data_ov002_022d008c + 0xd44) = func_ov002_021afff0(2);
        } else {
            func_ov002_021ae584(0x38);
        }
        return 0x7f;
    case 0x7f:
        func_ov002_0226b13c(((struct Self *)self)->player, ((struct Self *)self)->idx, 1, *(int *)(data_ov002_022d008c + 0xd44));
        return 0x7e;
    case 0x7e:
        if (*(unsigned short *)(data_ov002_022d0d8c + 0xb2)) {
            if (data_ov002_022cd314.player == ((struct Self *)self)->player && data_ov002_022cd314.idx == ((struct Self *)self)->idx) {
                func_ov002_021de3c0(self, data_ov002_022cd314.other, data_ov002_022cd314.otheridx);
            } else {
                func_ov002_021de3c0(self, data_ov002_022cd314.player, data_ov002_022cd314.idx);
            }
        }
        return 0;
    }
    return 0;
}
