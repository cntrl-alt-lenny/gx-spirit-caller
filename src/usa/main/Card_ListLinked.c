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

extern card_ctx_t gCardData;
extern card_test_t data_020be6a0[];
extern int gCardTableLength;
extern unsigned int Card_GetId(int id);
extern int Card_WasObtained(int a);

int Card_ListLinked(int id, unsigned short *out) {
    int k;
    card_pair_t *pairs;
    card_test_t test;
    int count;
    int results[36];
    int i;
    int j;

    pairs = gCardData.p0->pairs;
    count = 0;
    for (i = 0; i < 35U; i++) {
        results[i] = data_020be6a0[i](id);
    }

    i = gCardTableLength;
    for (j = 0; j < 0x19c; j++) {
        unsigned int first = pairs[j].first;
        if (id == first) {
            unsigned int second = pairs[j].second;
            if (second < 36) {
                test = data_020be6a0[second];
                for (k = 1; k < i; k++) {
                    unsigned int card = Card_GetId(k);
                    if (Card_WasObtained(card) && test(card)) {
                        if (!out) {
                            return 1;
                        }
                        out[count++] = card;
                    }
                }
            } else if (Card_WasObtained(second)) {
                if (!out) {
                    return 1;
                }
                out[count++] = second;
            }
        } else if (id == pairs[j].second) {
            if (Card_WasObtained(first)) {
                if (!out) {
                    return 1;
                }
                out[count++] = first;
            }
        } else if (pairs[j].second < 36 && results[pairs[j].second] && Card_WasObtained(first)) {
            if (!out) {
                return 1;
            }
            out[count++] = first;
        }
    }
    return count;
}
