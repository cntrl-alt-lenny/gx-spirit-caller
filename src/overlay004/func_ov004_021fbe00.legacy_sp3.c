extern void func_02093bfc(void);
extern void func_ov004_021fcc30(int state);

struct Msg {
    unsigned short type;
    unsigned short result;
};

void func_ov004_021fbe00(struct Msg *msg) {
    if (msg->result != 8) {
        return;
    }
    func_ov004_021fcc30(9);
    func_02093bfc();
}
