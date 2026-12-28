/* nan: the C library's nan(). It ignores the text and returns the
 * constant NaN, widened from float to double by _f2d. */
extern float gFloatNanBits;
extern double _f2d(float x);

double nan(const char *tag) {
    return _f2d(gFloatNanBits);
}
