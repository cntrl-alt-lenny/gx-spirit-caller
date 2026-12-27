/* func_0205cbb8: serve one open connection to a buddy: send what is waiting, read what has come,
 * then handle every complete message in the buffer. */
typedef struct {
    int callback;
    int param;
} Callback;
struct SendBuffer {
    char *data;
    int capacity, size, used;
};
struct Buffer {
    char *data;
    int size, used;
};
typedef struct {
    int state;
    int pad4;
    int sock;
    int profile;
    int timeout;
    int pad14;
    struct Buffer in;
    int pad24;
    struct SendBuffer out;
} Peer;
typedef struct {
    char pad0[0x1bc];
    Callback onMessage;
} Connection;
typedef struct {
    int profile;
    int date;
    char *text;
} Message;

extern void *GsMem_Alloc(int size);
extern int Gs_GetSeconds(int *out);
extern char *Gs_DuplicateString(void *self);
extern int func_02056b38(int *pp, int key, int type, char *text);
extern int func_020577d8(void *ctx, struct Buffer *buf);
extern int func_02057844(void *ctx, struct Buffer *buf, char **out, int *value,
                         int *length);
extern int func_02057980(void *ctx, int sock, struct SendBuffer *buf, int *out, int compact,
                         char *name);
extern int func_02057b00(int *ctx, int sock, struct Buffer *buf, int *out, int *done,
                         char *name);
extern int Gpi_QueueCallback(int *pp, Callback key, int message, void *src, int kind);
extern int func_0205ce40(void *pp, Peer *req);
extern int func_0205fd94(int *ctx, void *peer, int type, char *headers, char *text,
                         int length);
extern void Gpi_SetErrorString(void *context, char *message);
extern char data_02100cb8[];
extern char data_02100cbc[];
extern char data_02100ccc[];

#define CHECK(call) { int error = (call); if (error != 0) return error; }

int func_0205cbb8(int *ctx, Peer *peer) {
    Connection *connection = (Connection *)*ctx;
    int read, closed;
    Callback callback;
    char *text;
    int type, length;
    int result;

    if (peer->out.size != 0) {
        result = func_02057980(ctx, peer->sock, &peer->out, &closed, 1, data_02100cb8);
        if (closed || result != 0) {
            peer->state = 0x6a;
            return 0;
        }
    }
    if (peer->out.size == 0) {
        CHECK(func_0205ce40(ctx, peer));
        if (peer->state == 0x6a) return 0;
    }
    result = func_02057b00(ctx, peer->sock, &peer->in, &read, &closed, data_02100cb8);
    if (result != 0) {
        peer->state = 0x6a;
        return 0;
    }
    if (read > 0) peer->timeout = Gs_GetSeconds(0) + 300;

    do {
        CHECK(func_02057844(ctx, &peer->in, &text, &type, &length));
        if (text != 0) {
            switch (type) {
            case 1:
                callback = connection->onMessage;
                if (callback.callback != 0) {
                    Message *message = (Message *)GsMem_Alloc(sizeof(Message));
                    if (message == 0) {
                        Gpi_SetErrorString(ctx, data_02100cbc);
                        return 1;
                    }
                    message->profile = peer->profile;
                    message->text = Gs_DuplicateString(text);
                    message->date = Gs_GetSeconds(0);
                    CHECK(Gpi_QueueCallback(ctx, callback, (int)message, 0, 2));
                }
                break;
            case 102:
                func_02056b38(ctx, peer->profile, 103, data_02100ccc);
                break;
            case 200:
            case 201:
            case 202:
            case 203:
            case 204:
            case 205:
            case 206:
            case 207:
            case 208:
                func_0205fd94(ctx, peer, type, peer->in.data, text, length);
                break;
            }
            func_020577d8(ctx, &peer->in);
        }
    } while (text != 0);

    if (closed) peer->state = 0x6a;
    return 0;
}
