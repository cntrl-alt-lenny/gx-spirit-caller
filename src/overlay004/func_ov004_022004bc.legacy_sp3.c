struct Node022004bc {
    struct Node022004bc *prev;
    struct Node022004bc *next;
};

struct Pool022004bc {
    char pad_0[0x19c];
    void *heap;
};

extern struct Pool022004bc *data_ov004_02293cb4;
extern void func_ov004_02200260(struct Node022004bc *node);
extern void func_ov004_021fe96c(void *heap, void *block);

void func_ov004_022004bc(struct Node022004bc *node)
{
    int index = 0;

    func_ov004_02200260(node);
    if ((char *)node >= (char *)&data_ov004_02293cb4[1]) {
        index = 1;
    }
    func_ov004_021fe96c(data_ov004_02293cb4[index].heap, node);
}
