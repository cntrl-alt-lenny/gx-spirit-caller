typedef short s16;
typedef struct Pair78 {
    s16 a, b;
} Pair78;

extern Pair78 gScriptModelRanges[]; /* [3] */
extern s16 gObject3dState;
extern s16 data_02186a0e;

int Script_SetModelRanges(int *arg) {
    int i;
    int sum = 0;
    Pair78 *entry = gScriptModelRanges;

    for (i = 0; i < 3; i++) {
        s16 t;

        entry->a = sum;
        entry->b = arg[i];
        t = entry->b; /* ldrsh, reused for sum and aee store */
        sum += t;
        if (i == 0) {
            gObject3dState = entry->a; /* fresh ldrsh of .a (=0) */
            data_02186a0e = t;
        }
        entry++;
    }
    return 1;
}
