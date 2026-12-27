extern int Script_FreeEffectMotions(void *);

int Script_ReleaseEffect(int *p) {
    if (*p == 0) {
        return 0;
    }
    *p = 0;
    Script_FreeEffectMotions(p);
    return 1;
}
