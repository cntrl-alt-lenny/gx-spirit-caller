typedef struct {
    char           _pad[0x19a];
    unsigned short h_19a;
} state_h19a_t;

void Script_FinishSpriteLoad(state_h19a_t *p) {
    p->h_19a &= ~0x40u;
}
