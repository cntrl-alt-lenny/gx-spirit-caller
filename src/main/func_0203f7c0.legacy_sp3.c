extern int func_020aaddc(const char *s);
extern int wcslen(const unsigned short *s);
extern int DwcHttp_AppendFormField(char *self, const char *s, const void *src, unsigned int size);
extern int DwcAuth_FormatDeviceFields(char *out, const void *in);
extern int DwcAuth_AppendRequestFields(char *self, const char *in, int flag);
extern unsigned long long data_0219d9d8;
extern int data_0219d9f8;
extern int data_0219d9cc;
extern char data_020fe5a0[], data_020fe5ac[], data_020fe5b4[], data_020fe5bc[];
extern char data_020fe5c4[], data_020fe5c8[], data_020fe5d0[];

int func_0203f7c0(char *self, const char *s, const unsigned short *wide) {
    char local[0x94];
    if (data_0219d9d8 == 0) {
        if (DwcHttp_AppendFormField(self, data_020fe5ac, data_020fe5a0, func_020aaddc(data_020fe5a0)))
            return 8;
    } else {
        if (DwcHttp_AppendFormField(self, data_020fe5ac, data_020fe5b4, func_020aaddc(data_020fe5b4)))
            return 8;
        if (DwcHttp_AppendFormField(self, data_020fe5bc, s, func_020aaddc(s)))
            return 8;
    }
    if (!DwcAuth_FormatDeviceFields(local, &data_0219d9d8))
        return 5;
    if (!DwcAuth_AppendRequestFields(self, local, data_0219d9f8))
        return 8;
    if (data_0219d9cc == 1) {
        if (DwcHttp_AppendFormField(self, data_020fe5c8, data_020fe5c4, func_020aaddc(data_020fe5c4)))
            return 8;
    }
    if (wcslen(wide) != 0) {
        if (DwcHttp_AppendFormField(self, data_020fe5d0, wide, wcslen(wide) * 2))
            return 8;
    }
    return 0;
}
