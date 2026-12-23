extern signed char *data_0219ebe4;

signed char *func_0206881c(signed char *s, int delim) {
    signed char *start;
    int c;

    if (s != 0) {
        data_0219ebe4 = s;
    }
    start = data_0219ebe4;
    while ((c = *data_0219ebe4) != 0 && c != delim) {
        data_0219ebe4++;
    }
    if (data_0219ebe4 == start) {
        start = 0;
    }
    if (c == 0) {
        return start;
    }
    *data_0219ebe4++ = 0;
    return start;
}
