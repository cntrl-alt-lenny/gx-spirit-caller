extern int func_020070c0(signed char *s);

int func_020070e8(signed char *text, signed char *pattern)
{
    int length = func_020070c0(pattern);
    int size = func_020070c0(text);
    int i;
    for (i = 0; i < size - length + 1; i++) {
        if (pattern[0] == text[i]) {
            int j;
            int different = 0;
            for (j = 0; j < length; j++) {
                if (text[i + j] != pattern[j]) {
                    different = 1;
                    break;
                }
            }
            if (different == 0)
                return i;
        }
    }
    return -1;
}
