extern char data_021a8c50[];
extern int func_020923d8(void *queue, unsigned short **out, int a);
extern void func_02092324(void *queue, unsigned short *msg, int a);
extern void func_020927e4(void *ptr, int size);

unsigned short *func_0209dcf4(void) {
    unsigned short *msg;
    if (func_020923d8(data_021a8c50, &msg, 0) == 0) {
        return 0;
    }
    func_020927e4(msg, 2);
    if (*msg & 0x8000) {
        return msg;
    }
    func_02092324(data_021a8c50, msg, 1);
    return 0;
}
