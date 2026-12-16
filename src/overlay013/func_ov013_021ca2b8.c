extern unsigned int func_0201ab2c(void);
extern char *func_0202c0c0(int);
extern char *func_020a69d0(char *, int);
extern int func_ov000_021b1e40(char *);
extern void func_ov000_021ae394(unsigned int, int, int, unsigned int);
extern char data_ov013_021cbdc0[];
typedef struct {
    char pad[0x16c];
    signed char choices[4];
} Work;
extern Work data_ov013_021cbc3c;
extern char data_ov013_021cbb1c[];
void func_ov013_021ca2b8(int page) {
    unsigned long buffer = (unsigned long)data_ov013_021cbdc0;
    Work *state = &data_ov013_021cbc3c;
    int bits = (int)func_0201ab2c();
    int count = 0;
    int i = 0;
    int index = page * 3;
    int start = index;
    int layout;
    int title;
    *(char *)buffer = 0;
    bits >>= index;
    while (bits != 0 && count < 4) {
        if (bits & 1) {
            int id;
            if (count == 3 && (bits & ~1)) {
                state->choices[count] = -1;
                id = 0x70b;
            } else {
                id = 0x70c + i + start;
                state->choices[count] = index;
            }
            func_020a69d0((char *)buffer, (int)func_0202c0c0(id));
            func_020a69d0((char *)buffer, (int)data_ov013_021cbb1c);
            count++;
        }
        bits >>= 1;
        index++;
        i++;
    }
    if (page != 0 && count < 4) {
        func_020a69d0((char *)buffer, (int)func_0202c0c0(0x70b));
        func_020a69d0((char *)buffer, (int)data_ov013_021cbb1c);
        state->choices[count] = -1;
        count++;
    }
    switch (count) {
    case 2: layout = 0; break;
    case 3: layout = 1; break;
    case 4: layout = 2; break;
    }
    title = func_ov000_021b1e40(func_0202c0c0(0x70a));
    func_ov000_021ae394(layout, title, func_ov000_021b1e40((char *)buffer), 1);
}
