typedef struct { int a; int b; } Pair;
typedef struct Owner Owner;
typedef struct { char _pad0[0x18]; int x18; } Src;
typedef struct Item Item;
struct Item { char _pad0[0x20]; Item *next; };
typedef struct { int x0; int x4; int x8; Pair key; } Entry;
extern int func_02045398(int a);
extern int func_0205ff4c(void *p, char *msg);
extern void func_0205ff60(int *a0, int a1, int a2);
extern int func_02060358(char **ctx, char *line, int check);
extern int func_020aaf60(unsigned char *s1, unsigned char *s2, int n);
extern void func_02058560(void *a0, int a1, int a2);
extern int func_020584b4(Owner **pp, Pair key, int a3, Src *src, int a5);
extern void func_0205bce4(Owner **pp, Item *item);
extern unsigned char data_0210110c[];
extern char data_02101114[];
extern char data_02101144[];

int func_0205fe48(Owner **pp, Entry *entry, char *line) {
    Pair key;
    int *p;
    int result;
    if (func_02060358((char **)pp, line, 1) != 0) return 4;
    if (func_020aaf60((unsigned char *)line, data_0210110c, 4) != 0) {
        func_0205ff60((int *)pp, 1, (int)data_02101114);
        func_02058560(pp, 3, 1);
        return 3;
    }
    key = entry->key;
    if (key.a != 0) {
        p = (int *)func_02045398(4);
        if (p == 0) {
            func_0205ff4c(pp, data_02101144);
            return 1;
        }
        *p = 0;
        result = func_020584b4(pp, key, (int)p, (Src *)entry, 0);
        if (result != 0) return result;
    }
    func_0205bce4(pp, (Item *)entry);
    return 0;
}
