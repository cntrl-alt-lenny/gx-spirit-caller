typedef struct {
    char unk00[0x84];
    void *queue;
} Work_02293c70;

extern Work_02293c70 *data_ov004_02293c70;
extern void func_ov004_021ff92c(int *p);
extern void func_ov004_021fe96c(void *queue, int value);

void func_ov004_021fdd38(int value, ...)
{
    func_ov004_021ff92c(&value);
    func_ov004_021fe96c(data_ov004_02293c70->queue, value);
}
