/* get_rootCA: find the entry in ctx's table whose first field matches key. */
typedef struct {
    int *name;
} Ent;
typedef struct {
    unsigned char _pad_00[0x814];
    Ent **table;
    int count;
} Ctx;
extern int strcmp(int *left, void *right);

Ent *get_rootCA(Ctx *c, void *key) {
    int i;
    Ent **t;
    int n;
    n = c->count;
    i = 0;
    if (n > 0) {
        t = c->table;
        do {
            if (strcmp(t[i]->name, key) == 0) {
                return t[i];
            }
            i++;
        } while (i < n);
    }
    return 0;
}
