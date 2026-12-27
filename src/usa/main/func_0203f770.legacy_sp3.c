extern int func_020aace8(const char *s);
extern int wcslen(const unsigned short *s);
extern int DwcHttp_AppendFormField(char *self, const char *s, const void *src, unsigned int size);
extern int DwcAuth_FormatDeviceFields(char *out, const void *in);
extern int DwcAuth_AppendRequestFields(char *self, const char *in, int flag);
extern unsigned long long data_0219d8f8;
extern int data_0219d918;
extern int data_0219d8ec;
extern char data_020fe4c0[], data_020fe4cc[], data_020fe4d4[], data_020fe4dc[];
extern char data_020fe4e4[], data_020fe4e8[], data_020fe4f0[];

int func_0203f770(char *self, const char *s, const unsigned short *wide) {
    char local[0x94];
    if (data_0219d8f8 == 0) {
        if (DwcHttp_AppendFormField(self, data_020fe4cc, data_020fe4c0, func_020aace8(data_020fe4c0)))
            return 8;
    } else {
        if (DwcHttp_AppendFormField(self, data_020fe4cc, data_020fe4d4, func_020aace8(data_020fe4d4)))
            return 8;
        if (DwcHttp_AppendFormField(self, data_020fe4dc, s, func_020aace8(s)))
            return 8;
    }
    if (!DwcAuth_FormatDeviceFields(local, &data_0219d8f8))
        return 5;
    if (!DwcAuth_AppendRequestFields(self, local, data_0219d918))
        return 8;
    if (data_0219d8ec == 1) {
        if (DwcHttp_AppendFormField(self, data_020fe4e8, data_020fe4e4, func_020aace8(data_020fe4e4)))
            return 8;
    }
    if (wcslen(wide) != 0) {
        if (DwcHttp_AppendFormField(self, data_020fe4f0, wide, wcslen(wide) * 2))
            return 8;
    }
    return 0;
}
