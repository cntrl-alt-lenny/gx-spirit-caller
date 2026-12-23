typedef struct {
    char  _pad[0x10];
    short field10;
    char  _12[0x46];
    void *handle;
} mgr_020379f8_t;

extern mgr_020379f8_t data_0219b200;
extern short data_020fe3a0;
extern int func_0208ade0(int arg0);
extern int func_0208aec4(void *handle, int flags, int id);

int func_020379a8(int id) {
    void *handle = data_0219b200.handle;

    if (handle == 0) {
        return 0;
    }
    if (data_0219b200.field10 >= 0) {
        return 0;
    }
    if (data_020fe3a0 >= 0) {
        func_0208ade0(id);
    } else if (func_0208aec4(handle, 0x3000, id) == 0) {
        return 0;
    }
    data_020fe3a0 = id;
    return 1;
}
