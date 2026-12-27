#include <runtime/string_compare.h>

typedef struct { int a; int b; } Pair;
typedef struct Owner Owner;
typedef struct { char _pad0[0x18]; int x18; } Src;
typedef struct Item Item;
struct Item { char _pad0[0x20]; Item *next; };
typedef struct { int x0; int x4; int x8; Pair key; } Entry;
extern void *GsMem_Alloc(int size);
extern void Gpi_SetErrorString(void *context, char *message);
extern void Gpi_SetError(int *context, int error, int message);
extern int func_020603cc(char **ctx, char *line, int check);
extern void Gpi_QueueError(void *context, int a1, int kind);
extern int Gpi_QueueCallback(Owner **pp, Pair key, int a3, Src *src, int a5);
extern void func_0205bd58(Owner **pp, Item *item);
extern unsigned char data_021011ec[];
extern char data_021011f4[];
extern char data_02101224[];

int func_0205febc(Owner **pp, Entry *entry, char *line) {
    Pair key;
    int *p;
    int result;
    if (func_020603cc((char **)pp, line, 1) != 0) return 4;
    if (strncmp((unsigned char *)line, data_021011ec, 4) != 0) {
        Gpi_SetError((int *)pp, 1, (int)data_021011f4);
        Gpi_QueueError(pp, 3, 1);
        return 3;
    }
    key = entry->key;
    if (key.a != 0) {
        p = (int *)GsMem_Alloc(4);
        if (p == 0) {
            Gpi_SetErrorString(pp, data_02101224);
            return 1;
        }
        *p = 0;
        result = Gpi_QueueCallback(pp, key, (int)p, (Src *)entry, 0);
        if (result != 0) return result;
    }
    func_0205bd58(pp, (Item *)entry);
    return 0;
}
