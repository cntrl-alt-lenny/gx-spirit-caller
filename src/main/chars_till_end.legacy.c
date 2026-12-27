int chars_till_end(char *str) {
    char *orig = str;
    while (*str != '.' && *str != 0) {
        str++;
    }
    return str - orig;
}
