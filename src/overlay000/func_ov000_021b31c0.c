extern int func_ov000_021b3030(char *buffer, int major, int minor, int group, int index);

int func_ov000_021b31c0(int major, int minor, int group, int unusedIndex) {
    char buffer[36];

    return func_ov000_021b3030(buffer, major, minor, group, 1);
}
