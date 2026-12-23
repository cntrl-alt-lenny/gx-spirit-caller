extern void SOCL_CreateSocket(void *p);

extern int data_02101d6c;
extern int data_02101d84;

void func_0206ee58(int a0, int sel) {
    if (sel == 1) {
        SOCL_CreateSocket(&data_02101d84);
    } else {
        SOCL_CreateSocket(&data_02101d6c);
    }
}
