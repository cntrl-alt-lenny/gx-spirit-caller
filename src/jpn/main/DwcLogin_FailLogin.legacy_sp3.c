typedef struct {
    char pad[0x14];
    void (*callback)(int, int, int);
    int arg;
} State;
extern State *gDwcLogin;
extern void Dwc_SetError(int a0, int a1);
extern void DwcLogin_ClearFields04And30(void);

void DwcLogin_FailLogin(int a0, int a1) {
    if (gDwcLogin == 0) return;
    if (a0 == 0) return;
    Dwc_SetError(a0, a1);
    if (gDwcLogin->callback != 0) {
        gDwcLogin->callback(a0, 0, gDwcLogin->arg);
    }
    DwcLogin_ClearFields04And30();
}
