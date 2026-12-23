extern void *func_ov004_0220035c(int slot, void *dst);
extern void func_ov004_021fe828(int slot, int id, void *dst);

void *func_ov004_021fe7f0(int slot, int id) {
    int buf[2];
    void *dst;

    dst = func_ov004_0220035c(slot, buf);
    func_ov004_021fe828(slot, id, dst);
    return dst;
}
