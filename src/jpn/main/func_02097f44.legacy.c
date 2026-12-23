typedef struct {
    int a;
    int b;
} Pair;

extern int func_02098068(Pair *out, const char *name);
extern int func_02097f94(void *self, Pair p);

/* Open the file called name: look its ID up, then open by ID. */
int func_02097f44(void *self, const char *name) {
    Pair p;
    if (func_02098068(&p, name) != 0 && func_02097f94(self, p) != 0) {
        return 1;
    }
    return 0;
}
