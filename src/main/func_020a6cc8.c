/* func_020a6cc8: the C library's nan(). It ignores the text and returns the
 * constant NaN, widened from float to double by func_020b30e4. */
extern float data_02102838;
extern double func_020b30e4(float x);

double func_020a6cc8(const char *tag) {
    return func_020b30e4(data_02102838);
}
