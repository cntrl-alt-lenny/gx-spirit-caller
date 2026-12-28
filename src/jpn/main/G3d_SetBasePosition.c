/* G3d_SetBasePosition: clone of G3d_SetBaseScale against gG3dGlobal_BasePosition. */

typedef struct {
    unsigned int a, b, c;
} triple_020822c8_t;

typedef struct {
    char         _pad[0xfc];
    unsigned int f_fc;
} state_020822c8_t;

extern triple_020822c8_t gG3dGlobal_BasePosition;
extern state_020822c8_t  gG3dGlobal;

void G3d_SetBasePosition(const triple_020822c8_t *src) {
    gG3dGlobal_BasePosition = *src;
    gG3dGlobal.f_fc &= ~0xa4u;
}
