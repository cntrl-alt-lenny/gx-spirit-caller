struct Node02200a54 {
    struct Node02200a54 *prev;
    struct Node02200a54 *next;
};

struct Task02200a54 {
    struct Node02200a54 node;
    int unk_8;
    int lock;
    unsigned char unk_10;
    unsigned char locked;
};

struct Entry02200a54 {
    void *heap;
    char pad_4[0x3c];
};

extern struct Entry02200a54 *data_ov004_02293cec;
extern void func_ov004_021ff92c(int *lock);
extern void func_ov004_02200260(struct Node02200a54 *node);
extern void func_ov004_021fe96c(void *heap, void *block);

void func_ov004_02200a54(int index, struct Task02200a54 *task)
{
    if (task->locked) {
        func_ov004_021ff92c(&task->lock);
    }
    func_ov004_02200260(&task->node);
    func_ov004_021fe96c(data_ov004_02293cec[index].heap, task);
}
