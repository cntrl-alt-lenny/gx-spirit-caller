#pragma thumb on
extern long long _u32_div_f(int a, int b);
int func_ov004_021dc154(int *state) {
    unsigned char *S = (unsigned char *)state[2];
    int mod = state[3];
    int i = (unsigned char)(int)(_u32_div_f(state[0] + 1, mod) >> 32);
    unsigned char si = S[i];
    int j = (unsigned char)(int)(_u32_div_f(si + state[1], mod) >> 32);
    unsigned char sj = S[j];
    state[0] = i;
    state[1] = j;
    S[j] = si;
    S[i] = sj;
    return S[(int)(_u32_div_f(si + sj, state[3]) >> 32)];
}
