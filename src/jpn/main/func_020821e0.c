/* func_020821e0: clone of func_020821b8 against data_021a18b8. */

typedef struct {
    unsigned int a, b, c;
} triple_020822c8_t;

typedef struct {
    char         _pad[0xfc];
    unsigned int f_fc;
} state_020822c8_t;

extern triple_020822c8_t data_021a18b8;
extern state_020822c8_t  data_021a17d8;

void func_020821e0(const triple_020822c8_t *src) {
    data_021a18b8 = *src;
    data_021a17d8.f_fc &= ~0xa4u;
}
