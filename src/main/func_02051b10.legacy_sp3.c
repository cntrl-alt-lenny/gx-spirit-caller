/* One slot per registered id (100..253). */
typedef struct {
    unsigned char id;
    unsigned char valueIsInt;
    unsigned short unk2;
    char *name;
    int value;
} Slot;
extern Slot data_0219dcb4[];
extern void func_0204548c(int a, int b, int c);
extern void *func_020454cc(int arg0, int arg1);
extern int func_0204b3d0(void);
extern void func_02050054(int a0, int a1);
extern void func_02067850(int idx, int val);
extern int func_020aaddc(const char *s);
extern char *func_020aadf8(char *dst, const char *src);
extern int func_020aaf40(const char *a, const char *b);

int func_02051b10(unsigned int id, const char *s, int value) {
    if (s == 0 || value == 0) return 0;
    if (id >= 100 && data_0219dcb4[id - 100].id != 0) {
        if (data_0219dcb4[id - 100].name != 0 && func_020aaf40(data_0219dcb4[id - 100].name, s) != 0) return 0;
    } else {
        id = func_0204b3d0();
        if (id == 0) return 0;
    }
    data_0219dcb4[id - 100].id = id;
    data_0219dcb4[id - 100].valueIsInt = 1;
    data_0219dcb4[id - 100].unk2 = 0;
    if (data_0219dcb4[id - 100].name != 0) func_0204548c(4, (int)data_0219dcb4[id - 100].name, 0);
    data_0219dcb4[id - 100].name = func_020454cc(4, func_020aaddc(s) + 1);
    if (data_0219dcb4[id - 100].name == 0) {
        func_02050054(9, -0x13881);
        return 0;
    }
    func_020aadf8(data_0219dcb4[id - 100].name, s);
    data_0219dcb4[id - 100].value = value;
    func_02067850(id, (int)data_0219dcb4[id - 100].name);
    return id;
}
