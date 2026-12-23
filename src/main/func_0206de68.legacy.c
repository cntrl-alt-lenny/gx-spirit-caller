/* func_0206de68: close a socket. Returns 0 when it is closed or closing has
 * been queued, or a negative error: -28 bad handle, -26 already closing,
 * -39 not open. */

typedef struct {
    char pad0[0x68];
    void *owner;
    char pad6c[4];
    short flags;            /* 0x1 open, 0x10 closing */
    char pad72;
    signed char mode;       /* 0 and 4 are the stream kinds */
} Socket;

typedef struct {
    void *field_0;
    void *field_4;
    void *field_8;
    signed char field_c;
    unsigned char field_d;
} Obj_0206bf94_t;

extern int func_0206e474(int a0);
extern int func_0206e4a4(int param0);
extern int func_0206bef4(void *a, void *b);
extern Obj_0206bf94_t *func_0206bf94(void *a0, char *a1, int a2);
extern int func_0206bed8(int a, int b);
extern int func_0206ddc0(void *arg0);

static inline int is_open(const Socket *s) {
    int open = 0;
    if (s != 0) open = (s->flags & 1) != 0;
    return open;
}

static inline int is_closing(const Socket *s) {
    return (s->flags & 0x10) != 0;
}

static inline void set_flags(Socket *s, int flags) {
    s->flags |= flags;
}

static inline int is_stream(const Socket *s) {
    int stream = 1;
    if (s->mode != 0) {
        if (s->mode != 4) stream = 0;
    }
    return stream;
}

int func_0206de68(Socket *self) {
    Obj_0206bf94_t *command;

    if ((int)self <= 0) return -28;
    if (func_0206e474((int)self) != 0) return -26;
    if (func_0206e4a4((int)self) != 0) return 0;
    if (!is_open(self)) return -39;
    if (is_closing(self)) return -26;
    set_flags(self, 0x18);
    if (is_stream(self)) func_0206bef4(self->owner, 0);
    command = func_0206bf94((void *)func_0206ddc0, (char *)self, 1);
    command->field_8 = 0;
    func_0206bed8((int)self, (int)command);
    return 0;
}
