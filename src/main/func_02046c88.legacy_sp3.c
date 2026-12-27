typedef void (*Handler)(int, int, int, int, int, int);
typedef struct {
    char pad0[0x1c];
    void *store;
    int unknown;
    int state;
    char pad28[0x60];
    Handler handler;
    int handler_arg;
} Context;
typedef struct {
    int id;
    int type;
    char text[0x100];
    char other[0x100];
    int x;
    int y;
} Entry;
extern Context *gDwcControl;
extern char data_020ff918[], data_020ff91c[], data_020ff908[];
extern int Dwc_HasError(void);
extern void func_020467f4(void);
extern void Dwc_SetSessionState(int arg);
extern int DwcFriends_GetFriendProfileId(int index);
extern int Gp_IsBuddy(void *self, int key);
extern int Gp_GetBuddyIndex(void **a0, int a1, int *out);
extern int Gp_GetBuddyStatus(void *self, int index, Entry *out);
extern int Dwc_ReadDelimitedValue(char *key, char *out, char *text, int sep);
extern long strtoul(char *str, char **endptr, int base);
extern void func_0205121c(int a0, int a1, int a2, int a3, int a4);
extern void func_02046254(int a, int b, int c, int d, int e);
extern void Dwc_SetError(int a0, int a1);
extern int DwcFriends_SetPresence(int id, char *a, char *b);
int func_02046c88(int a0, Handler a1, int a2, int a3, int a4) {
    int index = -1;
    char number[4];
    Entry entry;
    int id;
    unsigned char first; unsigned char second;
    if (Dwc_HasError() != 0 || gDwcControl->state != 3) return 0;
    func_020467f4();
    gDwcControl->handler = a1;
    gDwcControl->handler_arg = a2;
    Dwc_SetSessionState(5);
    id = DwcFriends_GetFriendProfileId(a0);
    if (id == 0 || Gp_IsBuddy(&gDwcControl->store, id) == 0) {
        a3 = 11;
    } else {
        Gp_GetBuddyIndex(&gDwcControl->store, id, &index);
        Gp_GetBuddyStatus(&gDwcControl->store, index, &entry);
        if (entry.type != 6) {
            a3 = 11;
        } else {
            number[0] = '0';
            Dwc_ReadDelimitedValue(data_020ff918, number, entry.text, 47);
            first = strtoul(number, 0, 10);
            Dwc_ReadDelimitedValue(data_020ff91c, number, entry.text, 47);
            second = strtoul(number, 0, 10);
            if (second == first) {
                a3 = 13;
            } else {
                func_0205121c(id, (int)func_02046254, 0, a3, a4);
                return 1;
            }
        }
    }
    Dwc_SetError(a3, 0);
    gDwcControl->handler(a3, 0, 1, 0, 0, gDwcControl->handler_arg);
    if (gDwcControl != 0 && gDwcControl->state == 5) {
        Dwc_SetSessionState(3);
        DwcFriends_SetPresence(1, data_020ff908, 0);
    }
    return 1;
}


