#include <runtime/string.h>

extern void func_02094688(void *a, void *b, int n);
extern short data_020ff9b8;

int DwcData_GetMessageType(void *self) {
    char buf[12];
    func_02094688(self, buf, 8);
    if (memcmp(buf + 6, &data_020ff9b8, 2) == 0) {
        return *(unsigned short *)(buf + 4);
    }
    return 0;
}
