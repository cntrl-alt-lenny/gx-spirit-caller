extern int strncmp(void *left, void *right, int count);
extern void func_02060ad4(void *self, int offset);
extern void func_02060a3c(void *self, int offset);
extern void GsData_HandleGetDataReply(void *self, int offset);
extern void func_020608b4(void *self, int offset);

extern char data_0210137c[];
extern char data_02101388[];
extern char data_02101394[];
extern char data_021013a0[];

void GsData_DispatchReply(char *self, int offset) {
    self[offset] = 0;

    if (strncmp(self, data_0210137c, 8) == 0) {
        func_02060ad4(self, offset);
        return;
    }
    if (strncmp(self, data_02101388, 9) == 0) {
        func_02060a3c(self, offset);
        return;
    }
    if (strncmp(self, data_02101388, 9) == 0) {
        func_02060a3c(self, offset);
        return;
    }
    if (strncmp(self, data_02101394, 8) == 0) {
        GsData_HandleGetDataReply(self, offset);
        return;
    }
    {
        int r = strncmp(self, data_021013a0, 8);
        if (r != 0) {
            return;
        }
    }
    func_020608b4(self, offset);
}
