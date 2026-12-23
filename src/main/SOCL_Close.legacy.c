/* SOCL_Close: close a socket. Returns 0 when it is closed or closing has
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

extern int SOCL_SocketIsInTrash(int a0);
extern int SOCL_SocketIsInvalid(int param0);
extern int SOCLi_SendCommandPacket(void *a, void *b);
extern Obj_0206bf94_t *SOCLi_CreateCommandPacket(void *a0, char *a1, int a2);
extern int func_0206bed8(int a, int b);
extern int SOCLi_CloseCallBack(void *arg0);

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

int SOCL_Close(Socket *self) {
    Obj_0206bf94_t *command;

    if ((int)self <= 0) return -28;
    if (SOCL_SocketIsInTrash((int)self) != 0) return -26;
    if (SOCL_SocketIsInvalid((int)self) != 0) return 0;
    if (!is_open(self)) return -39;
    if (is_closing(self)) return -26;
    set_flags(self, 0x18);
    if (is_stream(self)) SOCLi_SendCommandPacket(self->owner, 0);
    command = SOCLi_CreateCommandPacket((void *)SOCLi_CloseCallBack, (char *)self, 1);
    command->field_8 = 0;
    func_0206bed8((int)self, (int)command);
    return 0;
}
