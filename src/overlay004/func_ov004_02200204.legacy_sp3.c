struct Owner {
    int unk0;
    void *list;
};

extern void func_ov004_02200224(void *list, void *node);

void func_ov004_02200204(struct Owner *owner, void *node) {
    func_ov004_02200224(owner->list, node);
}
