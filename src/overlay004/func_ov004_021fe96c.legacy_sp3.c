typedef struct {
    unsigned short size;
    unsigned char head;
    unsigned char tail;
    void *items[1];
} Queue;

extern unsigned int func_020905dc(unsigned int mask);
extern void func_02090624(unsigned int mask);
extern int func_0208bd88(int numer, int denom);
extern void func_02093bfc(void);

void func_ov004_021fe96c(Queue *queue, void *item) {
    unsigned int old;
    int next;

    old = func_020905dc(1);
    next = func_0208bd88(queue->tail + 1, queue->size);
    if (next == queue->head) {
        func_02093bfc();
    }
    queue->items[queue->tail] = item;
    queue->tail = next;
    func_02090624(old);
}
