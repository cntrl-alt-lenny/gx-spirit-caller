typedef struct {
    char *data;
} Owner;

typedef struct {
    int _f0;
    Owner *owner; /* +0x4 */
} State;

extern State *data_0219dba0;
extern int func_02047790(void);
extern int func_020553ac(Owner *owner, int id, char *a, char *b);

int func_02048fc4(int id, char *a, char *b) {
    if (data_0219dba0 == 0 || func_02047790() == 0) {
        return 0;
    }
    if (id == -1) {
        id = *(int *)(data_0219dba0->owner->data + 0x214);
    }
    if (a == 0) {
        a = data_0219dba0->owner->data + 0x218;
    }
    if (b == 0) {
        b = data_0219dba0->owner->data + 0x318;
    }
    return func_020553ac(data_0219dba0->owner, id, a, b);
}
