extern void SOCL_CreateSocket(void *p);

extern int data_02101e4c;
extern int data_02101e64;

void func_0206eecc(int a0, int sel) {
    if (sel == 1) {
        SOCL_CreateSocket(&data_02101e64);
    } else {
        SOCL_CreateSocket(&data_02101e4c);
    }
}
