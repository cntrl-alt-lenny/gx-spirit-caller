typedef struct {
    char *data;
} Owner;

typedef struct {
    int _f0;
    Owner *owner; /* +0x4 */
} State;

extern State *gDwcFriends;
extern int func_02047790(void);
extern int func_020553ac(Owner *owner, int id, char *a, char *b);

int func_02048fc4(int id, char *a, char *b) {
    if (gDwcFriends == 0 || func_02047790() == 0) {
        return 0;
    }
    if (id == -1) {
        id = *(int *)(gDwcFriends->owner->data + 0x214);
    }
    if (a == 0) {
        a = gDwcFriends->owner->data + 0x218;
    }
    if (b == 0) {
        b = gDwcFriends->owner->data + 0x318;
    }
    return func_020553ac(gDwcFriends->owner, id, a, b);
}
