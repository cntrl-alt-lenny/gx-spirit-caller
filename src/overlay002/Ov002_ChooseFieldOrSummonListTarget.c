typedef struct {
    char pad[0x14];
    int field_14;
} data_arg_t;

extern unsigned int Card_GetType(int id);
extern int Ov002_ChooseFieldTarget(data_arg_t *effect, int previous);
extern int Ov002_CanActivateSpecialSummonFromList(data_arg_t *effect, int b);
extern int Ov002_ChooseListTarget(data_arg_t *effect, int b);

int Ov002_ChooseFieldOrSummonListTarget(data_arg_t *a, int b) {
    if (Card_GetType(a->field_14) == 0x16) {
        return 1;
    }
    if (Card_GetType(a->field_14) == 0x17) {
        return Ov002_ChooseFieldTarget(a, b);
    }
    if (Ov002_CanActivateSpecialSummonFromList(a, b) == 0) {
        return 1;
    }
    return Ov002_ChooseListTarget(a, b);
}
