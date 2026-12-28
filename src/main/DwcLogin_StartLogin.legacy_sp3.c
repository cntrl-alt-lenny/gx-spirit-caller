/* DwcLogin_StartLogin: call DwcLogin_StartAuthentication(&DwcLogin_StartPresenceLogin, 0) (passes the
 * address of DwcLogin_StartPresenceLogin as a callback), then set fields of
 * *gDwcLogin: f_4 = 1, f_30 = 0. sp3 routing.
 *
 *     ldr r0,=DwcLogin_StartPresenceLogin ; mov r1,#0 ; bl DwcLogin_StartAuthentication
 *     ldr r0,=gDwcLogin ; mov r3,#1 ; ldr r2,[r0]
 *     mov r1,#0 ; str r3,[r2,#0x4]          ; (*p)->f_4 = 1
 *     ldr r0,[r0] ; str r1,[r0,#0x30]       ; (*p)->f_30 = 0
 *
 * DwcLogin_StartPresenceLogin is passed by address (a function pointer literal in
 * the pool). The struct base &gDwcLogin is held while *p is
 * reloaded for the second store. */

typedef struct {
    char _pad0[0x4];
    int  f_4;           /* +0x4 */
    char _pad1[0x28];
    int  f_30;          /* +0x30 */
} state_0204823c_t;

typedef void (*DwcAuthCallback)(char *authToken, char *challenge, int arg);

extern void DwcLogin_StartPresenceLogin(char *authToken, char *challenge, int unused);
extern void DwcLogin_StartAuthentication(DwcAuthCallback callback, int arg);
extern state_0204823c_t *gDwcLogin;

void DwcLogin_StartLogin(void) {
    DwcLogin_StartAuthentication(DwcLogin_StartPresenceLogin, 0);
    gDwcLogin->f_4 = 1;
    gDwcLogin->f_30 = 0;
}
