extern int SOCL_CreateSocket(void *p);

extern int data_02101e4c;
extern int data_02101e64;

int SOC_OpenSocket(int a0, int sel) {
    if (sel == 1) {
        return SOCL_CreateSocket(&data_02101e64);
    } else {
        return SOCL_CreateSocket(&data_02101e4c);
    }
}
