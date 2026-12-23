typedef struct {
    void *first;
    void *current;
    int field_8;
    unsigned char state;
} State;

extern State data_021a9850;
extern int data_021a984c;
extern void func_020a32e4(void);

void func_020a3308(void) {
    data_021a9850.first = 0;
    data_021a9850.current = 0;
    data_021a9850.state = 1;
    data_021a984c = 0;
    func_020a32e4();
}
