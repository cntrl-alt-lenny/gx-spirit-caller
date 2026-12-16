typedef struct {
    unsigned short first;
    unsigned short second;
} card_pair_t;

typedef struct card_inner {
    char _pad_0x00[0x38];
    card_pair_t *pairs;
} card_inner_t;

typedef struct card_ctx {
    card_inner_t *p0;
} card_ctx_t;

typedef int (*card_test_t)(int id);

extern card_ctx_t data_0219a93c;
extern card_test_t data_020be794[];
extern int data_020b4768;
extern unsigned int func_0202b0e0(int id);
extern int func_0202bb20(int a);

int func_0202b4f4(int id, unsigned short *out) {
    int k;
    card_pair_t *pairs;
    card_test_t test;
    int count;
    int results[36];
    int i;
    int j;

    pairs = data_0219a93c.p0->pairs;
    count = 0;
    for (i = 0; i < 35U; i++) {
        results[i] = data_020be794[i](id);
    }

    i = data_020b4768;
    for (j = 0; j < 0x19c; j++) {
        unsigned int first = pairs[j].first;
        if (id == first) {
            unsigned int second = pairs[j].second;
            if (second < 36) {
                test = data_020be794[second];
                for (k = 1; k < i; k++) {
                    unsigned int card = func_0202b0e0(k);
                    if (func_0202bb20(card) && test(card)) {
                        if (!out) {
                            return 1;
                        }
                        out[count++] = card;
                    }
                }
            } else if (func_0202bb20(second)) {
                if (!out) {
                    return 1;
                }
                out[count++] = second;
            }
        } else if (id == pairs[j].second) {
            if (func_0202bb20(first)) {
                if (!out) {
                    return 1;
                }
                out[count++] = first;
            }
        } else if (pairs[j].second < 36 && results[pairs[j].second] && func_0202bb20(first)) {
            if (!out) {
                return 1;
            }
            out[count++] = first;
        }
    }
    return count;
}
