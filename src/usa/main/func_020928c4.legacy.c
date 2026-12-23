extern unsigned int func_02092b90(unsigned int idx);
extern unsigned int func_02092ba4(unsigned int idx);
extern void func_0209294c(unsigned int idx, unsigned int v);

unsigned int func_020928c4(unsigned int idx, unsigned int size, unsigned int alignment) {
    unsigned int start;
    unsigned int end;
    unsigned int mask;
    start = func_02092b90(idx);
    if (start == 0) return 0;
    mask = ~(alignment - 1);
    start = (start + alignment - 1) & mask;
    end = start + size;
    end += alignment;
    end = mask & (end - 1);
    if (end > func_02092ba4(idx)) return 0;
    func_0209294c(idx, end);
    return start;
}



