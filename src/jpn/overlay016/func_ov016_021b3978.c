extern unsigned long long _ull_mod(unsigned long long value, unsigned long long divisor);
extern unsigned long long _ll_udiv(unsigned long long value, unsigned long long divisor);
void func_ov016_021b3978(unsigned short *out, unsigned int lo, unsigned int hi) {
    unsigned long long value = ((unsigned long long)hi << 32) | lo;
    unsigned short sum = 0;
    unsigned short power = 1;
    int i;
    for (i = 0; i < 12; i++) {
        unsigned long long digit = _ull_mod(value, 10);
        sum += digit * power;
        value = _ll_udiv(value, 10);
        power *= 10;
        if (i % 4 == 3) {
            *out++ = sum;
            sum = 0;
            power = 1;
        }
    }
}




