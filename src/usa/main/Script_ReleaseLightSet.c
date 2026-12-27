int Script_ReleaseLightSet(int *value) {
    if (*value == 0) {
        return 0;
    }
    *value = 0;
    return 1;
}
