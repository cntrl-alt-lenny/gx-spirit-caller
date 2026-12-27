extern int strncmp(void *left, void *right, int count);
extern void func_02060a60(void *self, int offset);
extern void func_020609c8(void *self, int offset);
extern void GsData_HandleGetDataReply(void *self, int offset);
extern void func_02060840(void *self, int offset);

extern char data_0210129c[];
extern char data_021012a8[];
extern char data_021012b4[];
extern char data_021012c0[];

void GsData_DispatchReply(char *self, int offset) {
    self[offset] = 0;

    if (strncmp(self, data_0210129c, 8) == 0) {
        func_02060a60(self, offset);
        return;
    }
    if (strncmp(self, data_021012a8, 9) == 0) {
        func_020609c8(self, offset);
        return;
    }
    if (strncmp(self, data_021012a8, 9) == 0) {
        func_020609c8(self, offset);
        return;
    }
    if (strncmp(self, data_021012b4, 8) == 0) {
        GsData_HandleGetDataReply(self, offset);
        return;
    }
    {
        int r = strncmp(self, data_021012c0, 8);
        if (r != 0) {
            return;
        }
    }
    func_02060840(self, offset);
}
