extern int Ov002_Random(int n);
extern int Ov002_EffectFitsSlot(void *name, int arg1, int id);
extern void Ov002_AddTarget(void *name, int arg1, int id);

int func_ov002_0228d788(void *name, int arg1) {
    int arr[11];
    int i;
    int k, id, attempt;

    for (i = 0; i <= 10; i++) {
        arr[i] = i;
    }

    for (i = 10; i > 0; i--) {
        int j = Ov002_Random(i + 1);
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }

    for (attempt = 0; attempt < 2; attempt++) {
        for (k = 0; k <= 10; k++) {
            id = arr[k];
            if (Ov002_EffectFitsSlot(name, arg1, id)) {
                Ov002_AddTarget(name, arg1, id);
                return 1;
            }
        }
        arg1 ^= 1;
    }

    return 0;
}
