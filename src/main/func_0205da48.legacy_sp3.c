typedef struct Item Item;
typedef struct {
    char pad[0x13c];
    int busy;
    int remove;
} Detail;
struct Item {
    int kind;
    Detail *detail;
    char pad8[0xc];
    int state;
    int field18;
    int result;
    Item *next;
};
typedef struct {
    char pad0[0x210];
    int count;
    char pad214[0x210];
    Item *items;
} Owner;
extern int GsMem_Alloc(int a);
extern void GsMem_Free(int a);
extern void Gpi_SetErrorString(void *p, char *msg);
extern void func_0205bd58(Owner **pp, Item *item);
extern int func_0205dba4(Owner **pp, Item *item);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_02100e20[], data_02100e30[], data_02100e50[];
int func_0205da48(Owner **pp) {
    Owner *o = *pp;
    Item **array;
    Item *item;
    int count = 0;
    int i;
    int result;
    const char *message;
    if (o->count > 0) {
        array = (Item **)GsMem_Alloc(o->count * 4);
        if (array == 0) {
            Gpi_SetErrorString(pp, data_02100e20);
            return 1;
        }
        item = o->items;
        if (item != 0) {
            message = data_02100e30;
            do {
            if (item->kind == 3 && item->state != 5 && item->detail->busy == 0) {
                if (count >= o->count)
                    Assert_Fail(message, data_02100e50, 0, 0x563);
                array[count++] = item;
                item->detail->busy = 1;
            }
                item = item->next;
            } while (item != 0);
        }
        for (i = 0; i < count; i++) {
            result = func_0205dba4(pp, array[i]);
            if (result != 0)
                array[i]->result = result;
        }
        for (i = 0; i < count; i++) {
            Detail *detail = array[i]->detail;
            detail->busy = 0;
            if (detail->remove != 0)
                func_0205bd58(pp, array[i]);
        }
        GsMem_Free((int)array);
    }
    return 0;
}







