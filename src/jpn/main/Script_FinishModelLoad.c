typedef struct {
    char           _pad[0x16a];
    unsigned short h_16a;
} state_h16a_t;

void Script_FinishModelLoad(state_h16a_t *p) {
    p->h_16a &= ~0x400u;
}
