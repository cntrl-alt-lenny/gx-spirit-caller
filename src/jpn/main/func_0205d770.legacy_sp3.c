typedef struct { int a; int b; } Pair;
typedef struct Node Node;
struct Node { Pair key; int x8; int xc; int x10; Node *next; };
typedef struct { char pad[0x438]; Node *head; Node *tail; } Owner;
typedef struct { char pad[0x18]; int x18; } Src;
typedef struct Item Item;
struct Item { char pad[0xc]; Pair key; char more[0xc]; Item *next; };
typedef struct { int zero; int value; } Data;
extern int func_02045398(int a);
extern int func_020584b4(Owner **pp, Pair key, int a3, Src *src, int a5);
extern void func_02058560(Owner **pp, int arg, int kind);
extern void func_0205bce4(Owner **pp, Item *item);
extern int func_0205ff4c(void *p, char *msg);
extern void func_0205ff60(int *a0, int a1, int a2);
extern int func_02060250(char *line, char *key, char *out, int size);
extern int func_02060358(char **ctx, char *line, int check);
extern int func_020aaf60(unsigned char *s1, unsigned char *s2, int n);
extern int func_020acd0c(const char *s);
extern char data_02100cac[], data_02100cb4[], data_02100ce4[], data_02100cf0[];
int func_0205d770(Owner **pp, Item *item, char *line) {
    char buf[0x10];
    Pair key;
    int value;
    Data *data;
    int result;
    if (func_02060358((char **)pp, line, 1) != 0) return 4;
    if (func_020aaf60((unsigned char *)line, (unsigned char *)data_02100cac, 5) != 0) {
        func_0205ff60((int *)pp, 1, (int)data_02100cb4);
        func_02058560(pp, 3, 1);
        return 3;
    }
    if (func_02060250(line, data_02100ce4, buf, 0x10) == 0) {
        func_0205ff60((int *)pp, 1, (int)data_02100cb4);
        func_02058560(pp, 3, 1);
        return 3;
    }
    value = func_020acd0c(buf);
    key = item->key;
    if (key.a != 0) {
        data = (Data *)func_02045398(8);
        if (data == 0) {
            func_0205ff4c(pp, data_02100cf0);
            return 1;
        }
        data->value = value;
        data->zero = 0;
        result = func_020584b4(pp, key, (int)data, (Src *)item, 0);
        if (result != 0) return result;
    }
    func_0205bce4(pp, item);
    return 0;
}
