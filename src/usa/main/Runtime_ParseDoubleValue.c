/* Runtime_ParseDoubleValue: thunk — `Runtime_ParseDouble` with r1 = mov #0x0. */

extern double Runtime_ParseDouble(const char *str, char **endptr);

double Runtime_ParseDoubleValue(const char *str) {
    return Runtime_ParseDouble(str, 0);
}
