#include <runtime/stdio.h>
#include <runtime/string_compare.h>

typedef struct { int a; int b; } Pair;
typedef struct Node Node;
struct Node { Pair key; int x8; int xc; int x10; Node *next; };
typedef struct { char pad[0x438]; Node *head; Node *tail; } Owner;
typedef struct { char pad[0x18]; int x18; } Src;
typedef struct Item Item;
struct Item { char pad[0xc]; Pair key; char more[0xc]; Item *next; };
typedef struct { int zero; int value; } Data;
extern void *GsMem_Alloc(int size);
extern int Gpi_QueueCallback(Owner **pp, Pair key, int a3, Src *src, int a5);
extern void Gpi_QueueError(Owner **context, int arg, int kind);
extern void func_0205bd58(Owner **pp, Item *item);
extern void Gpi_SetErrorString(void *context, char *message);
extern void Gpi_SetError(int *context, int error, int message);
extern int Gpi_CopyCommandValue(char *line, char *key, char *out, int size);
extern int func_020603cc(char **ctx, char *line, int check);
extern char data_02100d8c[], data_02100d94[], data_02100dc4[], data_02100dd0[];
int func_0205d7e4(Owner **pp, Item *item, char *line) {
    char buf[0x10];
    Pair key;
    int value;
    Data *data;
    int result;
    if (func_020603cc((char **)pp, line, 1) != 0) return 4;
    if (strncmp((unsigned char *)line, (unsigned char *)data_02100d8c, 5) != 0) {
        Gpi_SetError((int *)pp, 1, (int)data_02100d94);
        Gpi_QueueError(pp, 3, 1);
        return 3;
    }
    if (Gpi_CopyCommandValue(line, data_02100dc4, buf, 0x10) == 0) {
        Gpi_SetError((int *)pp, 1, (int)data_02100d94);
        Gpi_QueueError(pp, 3, 1);
        return 3;
    }
    value = atol(buf);
    key = item->key;
    if (key.a != 0) {
        data = (Data *)GsMem_Alloc(8);
        if (data == 0) {
            Gpi_SetErrorString(pp, data_02100dd0);
            return 1;
        }
        data->value = value;
        data->zero = 0;
        result = Gpi_QueueCallback(pp, key, (int)data, (Src *)item, 0);
        if (result != 0) return result;
    }
    func_0205bd58(pp, item);
    return 0;
}
