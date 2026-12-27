typedef struct { char pad[0x108]; int x108; char pad10c[0xcc]; int x1d8; } Conn;
typedef struct { int words[0x81]; } Result;
typedef void (*ResultCb)(Conn **pp, Result *res, void *user);
typedef struct { char pad[0x1c]; void *value; } Obj;
typedef struct {
    int f0, state, f8, fc, f10;
    void (*callback)(int, void *, int);
    int arg;
    Obj *obj;
    char pad[0x10];
    int active;
} State;
extern State *gDwcLogin;
extern char data_020ff920[];
extern int func_020468ec(void);
extern void DwcLogin_HandleProfileReply(Conn **pp, Result *res, void *user);
extern int DwcLogin_CheckGpResult(int param);
extern void DwcLogin_FailLogin(int a0, int a1);
extern int DwcFriends_SetPresence(int id, char *a, char *b);
extern int func_02051618(void *value);
extern int Gp_RequestProfile(Conn **pp, void *buf, int a2, int a3, ResultCb cb, void *user);
void DwcLogin_HandleGpConnect(Conn **pp, Result *res, void *user) {
    gDwcLogin->active = 0;
    if (res->words[0] == 0) {
        if (gDwcLogin->state == 2) {
            if (gDwcLogin->obj->value == (void *)res->words[1]) {
                gDwcLogin->state = 5;
                if (DwcLogin_CheckGpResult(DwcFriends_SetPresence(1, data_020ff920, 0))) return;
                gDwcLogin->callback(0, (void *)res->words[1], gDwcLogin->arg);
                if (func_020468ec()) return;
                if (func_02051618((void *)res->words[1])) return;
            } else {
                DwcLogin_FailLogin(6, (int)0xffff15a0);
            }
        } else if (gDwcLogin->state == 3) {
            if (DwcLogin_CheckGpResult(Gp_RequestProfile(pp, (void *)res->words[1], 0, 0, DwcLogin_HandleProfileReply, 0))) return;
        }
    } else {
        DwcLogin_CheckGpResult(res->words[0]);
    }
}
