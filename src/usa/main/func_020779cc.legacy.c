/* func_020779cc: bounds-checked forward to func_02091734. */
extern void *data_021a62f0[];
extern void func_02091734(void *ptr, int id);

void func_020779cc(int id) {
    if ((unsigned int)id >= 0x20) return;
    func_02091734(data_021a62f0[1], id);
}
