/* Dwc_InitSession: set up the friends match, like the SDK's DWC_InitFriendsMatch:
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
    void (*received)(void *, int, int, int);
    void (*closed)(void *, int);
    void (*ping)(void *, void *);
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

extern Context *gDwcControl;
extern char data_0219e528[];     /* the game name */
extern char data_0219e628[];     /* the secret key */

extern void func_0204529c(void);
extern void func_02045d00(void *p, void *arg1);
extern void func_02045d0c(void *obj, int reason);
extern void func_02046088(void *p, int arg1, int arg2, int arg3);
extern void func_0204642c(int a0, int a1);
extern void func_020467f4(void);
extern void func_0204827c(void *login, int user, int connection, int productId,
                          int gameCode, int name, int handler, int arg);
extern void func_02049554(void *state, int connection, int name, int friendList,
                          int friendCount);
extern void func_020501cc(Obj020624cc *obj, int action);
extern void func_020517a0(void *match, int connection, int socket, int callbacks,
                          int gameName, int secretKey, int friendList, int friendCount);
extern void func_02052674(void *a0);
extern void func_02094688(const void *src, void *dst, unsigned int n);
extern int func_020aaddc(const char *s);

void Dwc_InitSession(Context *ctx, UserData *user, int productId, const char *gameName,
                   const char *secretKey, int sendBufferSize, int receiveBufferSize,
                   int friendList, int friendCount) {
    unsigned int len;

    gDwcControl = ctx;
    func_0204529c();
    gDwcControl->unk0 = 0;
    gDwcControl->callbacks.connected = func_020501cc;
    gDwcControl->callbacks.received = func_02046088;
    gDwcControl->callbacks.closed = func_02045d0c;
    gDwcControl->callbacks.ping = func_02045d00;
    gDwcControl->sendBufferSize = sendBufferSize ? sendBufferSize : 0x2000;
    gDwcControl->receiveBufferSize = receiveBufferSize ? receiveBufferSize : 0x2000;
    gDwcControl->connection = 0;
    gDwcControl->user = user;
    gDwcControl->state = 0;
    gDwcControl->oldState = 0;
    gDwcControl->selection = 0;
    gDwcControl->unk2d = 0;
    gDwcControl->current = 0;
    gDwcControl->gameName = data_0219e528;
    gDwcControl->secretKey = data_0219e628;
    gDwcControl->loginHandler = 0;
    gDwcControl->loginArg = 0;
    gDwcControl->unk78Handler = 0;
    gDwcControl->unk78Arg = 0;
    gDwcControl->handler = 0;
    gDwcControl->handlerArg = 0;
    gDwcControl->wideHandler = 0;
    gDwcControl->wideArg = 0;
    gDwcControl->unk90 = 0;
    gDwcControl->unk94 = 0;

    func_020467f4();
    func_0204827c(gDwcControl->login, (int)user, (int)&gDwcControl->connection, productId,
                  user->gameCode, (int)gDwcControl->name, (int)func_0204642c, 0);
    func_02049554(gDwcControl->friends, (int)&gDwcControl->connection,
                  (int)gDwcControl->name, friendList, friendCount);
    func_020517a0(gDwcControl->match, (int)&gDwcControl->connection,
                  (int)gDwcControl, (int)&gDwcControl->callbacks,
                  (int)data_0219e528, (int)data_0219e628, friendList, friendCount);
    func_02052674(gDwcControl->transport);

    len = (unsigned int)func_020aaddc(gameName) >= 0x100 ? 0xff : func_020aaddc(gameName);
    func_02094688(gameName, data_0219e528, len);
    data_0219e528[len] = 0;
    len = (unsigned int)func_020aaddc(secretKey) >= 0x100 ? 0xff : func_020aaddc(secretKey);
    func_02094688(secretKey, data_0219e628, len);
    data_0219e628[len] = 0;
}
