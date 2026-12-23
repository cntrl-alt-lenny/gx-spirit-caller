/* func_020a6cc8: the C library's nan(). It ignores the text and returns the
 * constant NaN, widened from float to double by _f2d. */
extern float data_02102838;
extern double _f2d(float x);

double func_020a6cc8(const char *tag) {
    return _f2d(data_02102838);
}
