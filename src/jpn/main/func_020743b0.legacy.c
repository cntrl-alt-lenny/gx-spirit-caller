typedef struct { char pad[0x64]; unsigned int flag; } ctx_020919d8_t;
typedef struct { ctx_020919d8_t *ctx; int active; unsigned char state; } Conn;
typedef struct Node { char pad[0x68]; struct Node *next; char pad6c[0x38]; Conn *conn; } Node;
typedef struct { char pad[8]; Node *head; } List;
typedef struct { char pad[4]; unsigned short active; char pad6[0x2e]; void *arg; } Entry;
extern int data_0219ee3c, data_0219edf8, data_0219ee08, data_0219ee0c, data_0219ee18;
extern struct { int a, b; } data_0219ee54;
extern char data_0219eeb0[];
extern List data_021a62f0;
extern Entry data_0219f458[8];
extern void (*data_0219ee2c)(void *);
extern int func_020744f8(void);
extern void func_020918f0(ctx_020919d8_t *ctx);
extern int func_02094500(void *p, int a, int b);
void func_020743b0(int arg) {
    int was_active = data_0219ee3c != 0;
    Node *node;
    int i;
    Entry *entry;
    data_0219edf8 = arg;
    data_0219ee3c = 0;
    data_0219ee08 = 0;
    data_0219ee18 = 0;
    data_0219ee54.a = 0;
    data_0219ee54.b = 0;
    data_0219ee0c = 0;
    if (!was_active) return;
    func_02094500(data_0219eeb0, 0, 0x60);
    for (node = data_021a62f0.head; node; node = node->next) {
        Conn *conn = node->conn;
        if (conn && conn->ctx) {
            if (conn->state != 10 && conn->state != 11) conn->state = 0;
            if (conn->active) {
                conn->active = 0;
                func_020918f0(conn->ctx);
            }
        }
    }
    for (entry = data_0219f458, i = 0; i < 8; i++, entry++) {
        if (entry->active) {
            data_0219ee2c(entry->arg);
            entry->active = 0;
        }
    }
    func_020744f8();
}




