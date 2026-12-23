typedef struct {
    unsigned int a : 8;
    unsigned int b : 4;
    unsigned int c : 8;
    unsigned int rest : 12;
} Entry;

extern Entry data_020c590c[1];
extern int func_02018f4c(void);
extern int func_02018f5c(void);

Entry *func_0201af40(int c) {
    int a = func_02018f4c();
    int b = func_02018f5c();
    unsigned int i;
    Entry *p = data_020c590c;

    for (i = 0; i < 1; i++, p++) {
        if (p->a == a && p->b == b && p->c == c) {
            return p;
        }
    }
    return 0;
}
