extern int strncmp(void *self, void *key, int len);
extern void func_02060ad4(void *self, int offset);
extern void func_02060a3c(void *self, int offset);
extern void func_02060958(void *self, int offset);
extern void func_020608b4(void *self, int offset);

extern char data_0210137c[];
extern char data_02101388[];
extern char data_02101394[];
extern char data_021013a0[];

void func_020607b0(char *self, int offset) {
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
        func_02060958(self, offset);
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
