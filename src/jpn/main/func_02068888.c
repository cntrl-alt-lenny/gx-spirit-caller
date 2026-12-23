typedef struct {
    char *s[2];
} pair_020688fc_t;

extern pair_020688fc_t data_020bed80;
extern int func_020aae4c(void *a, void *b);

int func_02068888(char *str) {
    pair_020688fc_t list = data_020bed80;
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (func_020aae4c(str, list.s[i]) == 0) {
            return 0;
        }
    }
    return 1;
}
