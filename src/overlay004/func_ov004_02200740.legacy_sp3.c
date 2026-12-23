int func_ov004_02200740(const unsigned char *str, int max)
{
    int i;

    for (i = 0; i < max; i++) {
        if (str[i] == 0) {
            break;
        }
    }
    return i;
}
