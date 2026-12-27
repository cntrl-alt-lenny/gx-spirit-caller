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
extern void *GsMem_Alloc(int size);
extern void GsMem_Free(void *block);
extern void Gpi_SetErrorString(void *context, char *message);
extern void func_0205bce4(Owner **pp, Item *item);
extern int Gpi_ProcessSearchOperation(Owner **ctx, Item *req);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_02100d40[], data_02100d50[], data_02100d70[];
int func_0205d9d4(Owner **pp) {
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
            Gpi_SetErrorString(pp, data_02100d40);
            return 1;
        }
        item = o->items;
        if (item != 0) {
            message = data_02100d50;
            do {
            if (item->kind == 3 && item->state != 5 && item->detail->busy == 0) {
                if (count >= o->count)
                    Assert_Fail(message, data_02100d70, 0, 0x563);
                array[count++] = item;
                item->detail->busy = 1;
            }
                item = item->next;
            } while (item != 0);
        }
        for (i = 0; i < count; i++) {
            result = Gpi_ProcessSearchOperation(pp, array[i]);
            if (result != 0)
                array[i]->result = result;
        }
        for (i = 0; i < count; i++) {
            Detail *detail = array[i]->detail;
            detail->busy = 0;
            if (detail->remove != 0)
                func_0205bce4(pp, array[i]);
        }
        GsMem_Free(array);
    }
    return 0;
}







