extern int SOCL_CreateSocket(void *p);

extern int data_02101d6c;
extern int data_02101d84;

int func_0206ee58(int a0, int sel) {
    if (sel == 1) {
        return SOCL_CreateSocket(&data_02101d84);
    } else {
        return SOCL_CreateSocket(&data_02101d6c);
    }
}
