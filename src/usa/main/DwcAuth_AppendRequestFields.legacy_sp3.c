#include <nitro/os_format.h>

extern int func_020aace8(const char *s);
extern int wcslen(const unsigned short *s);
extern int DwcHttp_AppendFormField(char *self, const char *s, const void *src, unsigned int size);
extern int func_020416a8(void *self, const char *, const char *value);
extern char data_020fe5ac[], data_020fe5b8[], data_020fe5c0[], data_020fe5c8[], data_020fe5d0[], data_020fe5d8[], data_020fe5e0[], data_020fe5e8[], data_020fe5f0[], data_020fe5f8[], data_020fe600[], data_020fe608[], data_020fe610[], data_020fe618[], data_020fe620[], data_020fe628[], data_020fe640[], data_020fe64c[];
int DwcAuth_AppendRequestFields(char *self, const char *in, int flag) {
    char buf[0x21];
    OS_SNPrintf(buf, 0x21, data_020fe5ac, 1, 2);
    if (DwcHttp_AppendFormField(self, data_020fe5b8, buf, func_020aace8(buf))) return 0;
    if (DwcHttp_AppendFormField(self, data_020fe5c0, in, func_020aace8(in))) return 0;
    if (DwcHttp_AppendFormField(self, data_020fe5c8, in + 0xe, func_020aace8(in + 0xe))) return 0;
    if (DwcHttp_AppendFormField(self, data_020fe5d0, in + 0x41, func_020aace8(in + 0x41))) return 0;
    if (DwcHttp_AppendFormField(self, data_020fe5d8, in + 0x6f, func_020aace8(in + 0x6f))) return 0;
    if (DwcHttp_AppendFormField(self, data_020fe5e0, in + 0x15, func_020aace8(in + 0x15))) return 0;
    if (DwcHttp_AppendFormField(self, data_020fe5e8, in + 0x1a, func_020aace8(in + 0x1a))) return 0;
    if (DwcHttp_AppendFormField(self, data_020fe5f0, in + 0x1d, func_020aace8(in + 0x1d))) return 0;
    if (DwcHttp_AppendFormField(self, data_020fe5f8, in + 0x1f, func_020aace8(in + 0x1f))) return 0;
    if (DwcHttp_AppendFormField(self, data_020fe600, in + 0x2c, func_020aace8(in + 0x2c))) return 0;
    if (DwcHttp_AppendFormField(self, data_020fe608, in + 0x2f, func_020aace8(in + 0x2f))) return 0;
    if (DwcHttp_AppendFormField(self, data_020fe610, in + 0x34, func_020aace8(in + 0x34))) return 0;
    if (DwcHttp_AppendFormField(self, data_020fe618, in + 0x7e, wcslen((const unsigned short *)(in + 0x7e)) * 2)) return 0;
    if (flag == 1) {
        if (DwcHttp_AppendFormField(self, data_020fe620, in + 0x4e, func_020aace8(in + 0x4e))) return 0;
    }
    OS_SNPrintf(buf, 0x21, data_020fe628, 1, 2);
    if (func_020416a8(self, data_020fe640, buf)) return 0;
    if (func_020416a8(self, data_020fe64c, in + 0x15)) return 0;
    return 1;
}
