typedef struct { int a,b; } Pair;
typedef struct Node Node;
struct Node { int kind; int p4,p8,key; char pad[0x2c]; Node *next; };
typedef struct { char pad[0x100]; int active; char pad104[0x330]; Node *head; } Owner;
typedef struct { int a,b,c; Pair callback; int x14,x18; int status; } Item;
extern int Gpi_HandleLoginReply(Owner **ctx, Item *entry, char *line);
extern int func_0205d770(Owner **pp, Item *item, char *line);
extern int Gpi_HandleProfileReply(Owner **pp, Item *item, char *line);
extern int func_0205fe48(Owner **pp, Item *entry, char *line);
extern void func_02060430(int a, ...);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_021009ac[], data_021009f4[], data_021009f8[];
int func_0205bbb0(Owner **pp, Item *item, char *line)
{
    int result = 0;
    switch (item->a) {
    case 0: result = Gpi_HandleLoginReply(pp, item, line); break;
    case 1: result = func_0205d770(pp, item, line); break;
    case 2: result = Gpi_HandleProfileReply(pp, item, line); break;
    case 4: result = func_0205fe48(pp, item, line); break;
    default:
        func_02060430((int)pp, data_021009ac, item->a);
        Assert_Fail(data_021009f4, data_021009f8, 0, 0x146);
        break;
    }
    if (result != 0) item->status = result;
    return result;
}
