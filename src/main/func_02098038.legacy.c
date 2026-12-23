typedef struct {
    int a;
    int b;
} Pair;

extern int func_0209815c(Pair *out, const char *name);
extern int func_02098088(void *self, Pair p);

/* Open the file called name: look its ID up, then open by ID. */
int func_02098038(void *self, const char *name) {
    Pair p;
    if (func_0209815c(&p, name) != 0 && func_02098088(self, p) != 0) {
        return 1;
    }
    return 0;
}
