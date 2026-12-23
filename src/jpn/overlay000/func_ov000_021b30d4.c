extern int func_ov000_021b2f44(char *buffer, int major, int minor, int group, int index);

int func_ov000_021b30d4(int major, int minor, int group, int unusedIndex) {
    char buffer[36];

    return func_ov000_021b2f44(buffer, major, minor, group, 1);
}
