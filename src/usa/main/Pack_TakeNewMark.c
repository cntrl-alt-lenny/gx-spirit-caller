typedef struct {
    char pad[0x19];
    unsigned char flag;
    char pad2[2];
} Entry_02009a68;

extern Entry_02009a68 data_021063d8[];
extern void Pack_UpdateState(int n);

int Pack_TakeNewMark(int n) {
    Entry_02009a68 *e;

    if (n > 0) {
        e = &data_021063d8[n - 1];
        Pack_UpdateState(n);
        if (e->flag == 1) {
            e->flag = 0;
            return 1;
        }
    }
    return 0;
}
