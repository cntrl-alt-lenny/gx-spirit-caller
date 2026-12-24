/* func_02047510: set up the friends match, like the SDK's DWC_InitFriendsMatch:
 * clears the state, starts the login, friend, match and transport parts and
 * copies the game name and its secret key, 255 characters at most. */
typedef struct Obj020624cc Obj020624cc;

typedef struct {
    char pad0[0x24];
    int gameCode;
} UserData;

/* The events of a connection between two consoles. */
typedef struct {
    void (*connected)(Obj020624cc *, int);
    void (*received)(void *);
    void (*closed)(void *, int);
    void (*ping)(void *);
} Callbacks;

typedef struct {
    int unk0;
    Callbacks callbacks;
    int sendBufferSize;
    int receiveBufferSize;
    void *connection;
    UserData *user;
    int state;
    int oldState;
    unsigned char selection;
    unsigned char unk2d;
    unsigned short name[26];
    int current;
    char *gameName;
    char *secretKey;
    void (*loginHandler)(int, int, int);
    int loginArg;
    void (*unk78Handler)(void *, void *, int);
    int unk78Arg;
    void (*handler)(int, int, int);
    int handlerArg;
    void (*wideHandler)(int, int, int, int, int, int);
    int wideArg;
    int unk90;
    int unk94;
    /* The states of the four parts. */
    char login[0x260];
    char friends[0x5c];
    char match[0x47c];
    char transport[0x614];
} Context;

extern Context *data_0219da0c;
extern char data_0219e448[];     /* the game name */
extern char data_0219e548[];     /* the secret key */

extern void func_0204524c(void);
extern void func_02045c58(void *p);
extern void func_02045c64(void *p, int a);
extern void func_02045fe0(void *p);
extern void func_02046384(int a0, int a1);
extern void func_02046788(void);
extern void func_02048208(void *login, int user, int connection, int productId,
                          int gameCode, int name, int handler, int arg);
extern void func_020494e0(void *friends, int connection, int name, int friendList,
                          int friendCount);
extern void func_02050158(Obj020624cc *obj, int action);
extern void func_0205172c(void *match, int connection, int socket, int callbacks,
                          int gameName, int secretKey, int friendList, int friendCount);
extern void func_02052600(void *a0);
extern void func_02094688(const void *src, void *dst, unsigned int n);
extern int func_020aace8(const char *s);

void func_02047510(Context *ctx, UserData *user, int productId, const char *gameName,
                   const char *secretKey, int sendBufferSize, int receiveBufferSize,
                   int friendList, int friendCount) {
    unsigned int len;

    data_0219da0c = ctx;
    func_0204524c();
    data_0219da0c->unk0 = 0;
    data_0219da0c->callbacks.connected = func_02050158;
    data_0219da0c->callbacks.received = func_02045fe0;
    data_0219da0c->callbacks.closed = func_02045c64;
    data_0219da0c->callbacks.ping = func_02045c58;
    data_0219da0c->sendBufferSize = sendBufferSize ? sendBufferSize : 0x2000;
    data_0219da0c->receiveBufferSize = receiveBufferSize ? receiveBufferSize : 0x2000;
    data_0219da0c->connection = 0;
    data_0219da0c->user = user;
    data_0219da0c->state = 0;
    data_0219da0c->oldState = 0;
    data_0219da0c->selection = 0;
    data_0219da0c->unk2d = 0;
    data_0219da0c->current = 0;
    data_0219da0c->gameName = data_0219e448;
    data_0219da0c->secretKey = data_0219e548;
    data_0219da0c->loginHandler = 0;
    data_0219da0c->loginArg = 0;
    data_0219da0c->unk78Handler = 0;
    data_0219da0c->unk78Arg = 0;
    data_0219da0c->handler = 0;
    data_0219da0c->handlerArg = 0;
    data_0219da0c->wideHandler = 0;
    data_0219da0c->wideArg = 0;
    data_0219da0c->unk90 = 0;
    data_0219da0c->unk94 = 0;

    func_02046788();
    func_02048208(data_0219da0c->login, (int)user, (int)&data_0219da0c->connection, productId,
                  user->gameCode, (int)data_0219da0c->name, (int)func_02046384, 0);
    func_020494e0(data_0219da0c->friends, (int)&data_0219da0c->connection,
                  (int)data_0219da0c->name, friendList, friendCount);
    func_0205172c(data_0219da0c->match, (int)&data_0219da0c->connection,
                  (int)data_0219da0c, (int)&data_0219da0c->callbacks,
                  (int)data_0219e448, (int)data_0219e548, friendList, friendCount);
    func_02052600(data_0219da0c->transport);

    len = (unsigned int)func_020aace8(gameName) >= 0x100 ? 0xff : func_020aace8(gameName);
    func_02094688(gameName, data_0219e448, len);
    data_0219e448[len] = 0;
    len = (unsigned int)func_020aace8(secretKey) >= 0x100 ? 0xff : func_020aace8(secretKey);
    func_02094688(secretKey, data_0219e548, len);
    data_0219e548[len] = 0;
}
