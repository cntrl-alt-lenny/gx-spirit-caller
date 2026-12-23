typedef struct {
    char pad0[0x220];
    void *first;
    void *second;
} Entry;

typedef struct {
    Entry entries[2];
} Work;

extern Work *data_ov004_02293c74;
extern void func_ov004_022002a0(void *ptr, ...);
extern void func_ov004_021fe9cc(void *ptr, ...);
extern void func_ov004_021ff92c(void *ptr);

void func_ov004_021fe684(void) {
    int i;

    for (i = 0; i < 2; i++) {
        func_ov004_022002a0(data_ov004_02293c74->entries[i].first);
        func_ov004_021fe9cc(data_ov004_02293c74->entries[i].second);
    }
    func_ov004_021ff92c(&data_ov004_02293c74);
}
