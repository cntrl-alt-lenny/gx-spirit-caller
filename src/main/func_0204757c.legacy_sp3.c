/* func_0204757c: set up the friends match, like the SDK's DWC_InitFriendsMatch:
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
    char match[0x484];
    char transport[0x614];
} Context;

extern Context *data_0219daec;
extern char data_0219e528[];     /* the game name */
extern char data_0219e628[];     /* the secret key */

extern void func_0204529c(void);
extern void func_02045d00(void *p);
extern void func_02045d0c(void *p, int a);
extern void func_02046088(void *p);
extern void func_0204642c(int a0, int a1);
extern void func_020467f4(void);
extern void func_0204827c(void *login, int user, int connection, int productId,
                          int gameCode, int name, int handler, int arg);
extern void func_02049554(void *friends, int connection, int name, int friendList,
                          int friendCount);
extern void func_020501cc(Obj020624cc *obj, int action);
extern void func_020517a0(void *match, int connection, int socket, int callbacks,
                          int gameName, int secretKey, int friendList, int friendCount);
extern void func_02052674(void *a0);
extern void func_02094688(const void *src, void *dst, unsigned int n);
extern int func_020aaddc(const char *s);

void func_0204757c(Context *ctx, UserData *user, int productId, const char *gameName,
                   const char *secretKey, int sendBufferSize, int receiveBufferSize,
                   int friendList, int friendCount) {
    unsigned int len;

    data_0219daec = ctx;
    func_0204529c();
    data_0219daec->unk0 = 0;
    data_0219daec->callbacks.connected = func_020501cc;
    data_0219daec->callbacks.received = func_02046088;
    data_0219daec->callbacks.closed = func_02045d0c;
    data_0219daec->callbacks.ping = func_02045d00;
    data_0219daec->sendBufferSize = sendBufferSize ? sendBufferSize : 0x2000;
    data_0219daec->receiveBufferSize = receiveBufferSize ? receiveBufferSize : 0x2000;
    data_0219daec->connection = 0;
    data_0219daec->user = user;
    data_0219daec->state = 0;
    data_0219daec->oldState = 0;
    data_0219daec->selection = 0;
    data_0219daec->unk2d = 0;
    data_0219daec->current = 0;
    data_0219daec->gameName = data_0219e528;
    data_0219daec->secretKey = data_0219e628;
    data_0219daec->loginHandler = 0;
    data_0219daec->loginArg = 0;
    data_0219daec->unk78Handler = 0;
    data_0219daec->unk78Arg = 0;
    data_0219daec->handler = 0;
    data_0219daec->handlerArg = 0;
    data_0219daec->wideHandler = 0;
    data_0219daec->wideArg = 0;
    data_0219daec->unk90 = 0;
    data_0219daec->unk94 = 0;

    func_020467f4();
    func_0204827c(data_0219daec->login, (int)user, (int)&data_0219daec->connection, productId,
                  user->gameCode, (int)data_0219daec->name, (int)func_0204642c, 0);
    func_02049554(data_0219daec->friends, (int)&data_0219daec->connection,
                  (int)data_0219daec->name, friendList, friendCount);
    func_020517a0(data_0219daec->match, (int)&data_0219daec->connection,
                  (int)data_0219daec, (int)&data_0219daec->callbacks,
                  (int)data_0219e528, (int)data_0219e628, friendList, friendCount);
    func_02052674(data_0219daec->transport);

    len = (unsigned int)func_020aaddc(gameName) >= 0x100 ? 0xff : func_020aaddc(gameName);
    func_02094688(gameName, data_0219e528, len);
    data_0219e528[len] = 0;
    len = (unsigned int)func_020aaddc(secretKey) >= 0x100 ? 0xff : func_020aaddc(secretKey);
    func_02094688(secretKey, data_0219e628, len);
    data_0219e628[len] = 0;
}
