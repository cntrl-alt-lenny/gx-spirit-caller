#include <runtime/string.h>

extern void func_0203f540(int, void *);
extern char data_020fe470[];

int func_0203f6f0(int arg0) {
    char local[0x1c];
    func_0203f540(arg0, local);
    return memcmp(local, data_020fe470, 8) == 0;
}
