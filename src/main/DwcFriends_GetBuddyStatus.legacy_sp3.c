typedef struct {
    char _pad[4];
    unsigned int f_4;
    unsigned int f_8;
} state_v_t;
typedef struct { char pad[0x24]; int f_24; } context_t;
typedef struct { int id; int value; char first[0x100]; char second[0x100]; int a; int b; } Output;
typedef struct { int field_0; void *field_4; } State;
extern State *gDwcFriends;
extern int func_02047804(void);
extern void *DwcLogin_GetUserData(void);
extern int DWC_GetGsProfileId(context_t *self, state_v_t *p);
extern int Gp_GetBuddyIndex(void **a0, int a1, int *out);
extern int Gp_GetBuddyStatus(int *self, int index, Output *out);
int DwcFriends_GetBuddyStatus(state_v_t *entry, Output *out) {
    int index = 0;
    int id;
    enum { FALSE, TRUE } result;
    if (gDwcFriends == 0 || func_02047804() == 0) return 0;
    /* The context accessor exposes its pointer value as an integer. */
    id = DWC_GetGsProfileId(DwcLogin_GetUserData(), entry);
    if (id > 0) {
        if (Gp_GetBuddyIndex(gDwcFriends->field_4, id, &index) != 0) return 0;
    }
    if (id <= 0 || index == -1) return 0;
    if (Gp_GetBuddyStatus(gDwcFriends->field_4, index, out) != 0) result = FALSE;
    else result = TRUE;
    return result;
}
















