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
extern int func_02045398(int a);
/* Original call sets only r0; the thunk has unused tail arguments. */
extern int func_02045364();
extern void func_0205ff4c(void *p, char *msg);
extern void func_0205bce4(Owner **pp, Item *item);
extern int func_0205db30(Owner **pp, Item *item);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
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
        array = (Item **)func_02045398(o->count * 4);
        if (array == 0) {
            func_0205ff4c(pp, data_02100d40);
            return 1;
        }
        item = o->items;
        if (item != 0) {
            message = data_02100d50;
            do {
            if (item->kind == 3 && item->state != 5 && item->detail->busy == 0) {
                if (count >= o->count)
                    func_020a6c60(message, data_02100d70, 0, 0x563);
                array[count++] = item;
                item->detail->busy = 1;
            }
                item = item->next;
            } while (item != 0);
        }
        for (i = 0; i < count; i++) {
            result = func_0205db30(pp, array[i]);
            if (result != 0)
                array[i]->result = result;
        }
        for (i = 0; i < count; i++) {
            Detail *detail = array[i]->detail;
            detail->busy = 0;
            if (detail->remove != 0)
                func_0205bce4(pp, array[i]);
        }
        func_02045364((int)array);
    }
    return 0;
}







