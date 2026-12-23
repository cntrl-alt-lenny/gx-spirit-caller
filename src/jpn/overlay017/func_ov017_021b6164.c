typedef struct { unsigned int ids[17]; } Table;
typedef struct { int unused; unsigned int mode; unsigned char pad[0x18]; unsigned char choices[1]; } Menu;
extern const Table data_ov017_021b7df8;
extern char data_ov017_021b857c[256];
typedef struct { unsigned int unused; unsigned int language:3; unsigned int rest:29; } Settings;
extern Settings data_02104e6c;
extern int func_0202b0ac(int a0);
extern char *func_0202c06c(int id);
extern char *func_020aad04(char *dest, const char *src);
char *func_ov017_021b6164(Menu *p, int index) {
    switch (p->mode) {
    case 0: return func_0202c06c(p->choices[index] + 0x7bc);
    case 1: return func_0202c06c(p->choices[index] + 0x7d0);
    case 2: {
        char buffer[256];
        Table table = data_ov017_021b7df8;
        int n;
        char *s;
        if (p->choices[index] == 0) return func_0202c06c(0x79f);
        n = 0;
        func_020aad04(buffer, (const char *)func_0202b0ac(table.ids[p->choices[index]]));
        if (data_02104e6c.language == 2 && table.ids[p->choices[index]] == 0x190d) {
            if (buffer[0] != 0) {
                s = buffer;
                do {
                    if (*s != ' ') data_ov017_021b857c[n++] = *s;
                } while (*++s != 0);
            }
            data_ov017_021b857c[n] = 0;
        } else {
            func_020aad04(data_ov017_021b857c, buffer);
        }
        return data_ov017_021b857c;
    }
    case 3: return func_0202c06c(p->choices[index] + 0x76c);
    }
    return 0;
}



