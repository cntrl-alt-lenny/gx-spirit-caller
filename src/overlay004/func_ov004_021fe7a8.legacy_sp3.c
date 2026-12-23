typedef struct {
    unsigned short count;
    unsigned short unk2;
    int offset;
} Entry;

extern Entry *data_ov004_02293c78[];
extern void *func_ov004_021fe510(int index, int count, int flag);
extern void *func_ov004_021fe478(void *obj, int i);
extern void func_ov004_021fe828(int index, int id, void *dst);

void *func_ov004_021fe7a8(int index, int id, int flag) {
    void *obj = func_ov004_021fe510(index, data_ov004_02293c78[index][id].count, flag);
    func_ov004_021fe828(index, id, func_ov004_021fe478(obj, 0));
    return obj;
}
