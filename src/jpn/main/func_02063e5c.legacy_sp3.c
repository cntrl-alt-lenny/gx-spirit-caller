typedef struct Obj02061fa4 Obj02061fa4;
typedef struct {
    int f_0;
    unsigned short h_4;
    char _pad6[2];
    int f_8;
} state_020628fc_t;
typedef struct Context {
    int id;
    unsigned short tag;
    char pad6[2];
    struct Backend *backend;
    int state;
    char pad10[88];
    char key[32];
    char pad88[4];
    int time;
} Context;
struct Backend { char pad[32]; int callback; };
/* Original callers supply only self to this four-argument thunk. */
extern int func_02064364();
extern int func_020552bc(void);
extern int func_02060f68(void *, void *);
extern int func_02062888(state_020628fc_t *p);
extern void func_02061f30(Obj02061fa4 *self);
extern int func_02061ce8(struct Backend *, Context *, int, unsigned short, int, void *, int);
int func_02063e5c(Context *self, char *data, int size) {
    if (self->state != 3) return func_02064364((int)self) != 0;
    if (size < 32) return func_02064364((int)self) != 0;
    if (func_02060f68(data, self->key) == 0) return func_02064364((int)self) != 0;
    if (self->backend->callback == 0) {
        if (func_02062888((state_020628fc_t *)self) == 0) return 0;
        func_02061f30((Obj02061fa4 *)self);
        return 1;
    }
    self->state = 4;
    return func_02061ce8(self->backend, self, self->id, self->tag, func_020552bc() - self->time, data + 32, size - 32) != 0;
}

