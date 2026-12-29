#ifndef GAME_RUNTIME_MATH_H_
#define GAME_RUNTIME_MATH_H_

/* Convert numbers and evaluate floating point functions. */

extern int FX_DivS32(int numer, int denom);
extern long long FX_GetDivResultFx64c(void);
extern int FX_GetSqrtResult(void);
extern void FX_InvAsync(unsigned int x);
extern int Fx_Divide(int numerator, int denominator);
extern int Fx_GetReciprocal(unsigned int value);
extern double Runtime_AbsoluteDouble(double value);
extern int Runtime_AbsoluteInt(int x);
extern double Runtime_CopyDoubleSign(double magnitude, double sign);
extern double Runtime_ParseDouble(const char *str, char **endptr);
extern double Runtime_ParseDoubleValue(const char *str);
extern double Runtime_Power(double x, double y);
extern double Runtime_ScaleDoubleByPowerOfTwo(double x, int n);
extern double Runtime_SplitDoubleExponent(double x, int *eptr);
extern int __fpclassifyd(double value);
extern double __ieee754_pow(double x, double y);
extern int __signbitd(double x);
extern double _dflt(int x);
extern float _fflt(int x);
extern double nan(const char *tag);
extern double scalbn(double x, int n);

#endif /* GAME_RUNTIME_MATH_H_ */
