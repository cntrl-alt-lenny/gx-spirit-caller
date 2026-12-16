extern int data_021040ac[];

int func_020059b0(const void *key, char *base, int n, int size, int (*cmp)(const void *, const void *))
{
    char *p;
    int mid;
    int lo;
    int hi;
    int r;

    lo = 0;
    hi = n - 1;
    do {
        mid = (hi + lo) / 2;
        p = base + size * mid;
        r = cmp(key, p);
        if (r == 0) {
            mid--;
            while (p > base && cmp(key, base + mid * size) == 0) {
                p = base + size * (unsigned int)mid;
                mid--;
            }
            data_021040ac[10] = mid + 1;
            return mid + 1;
        }
        if (r < 0) {
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    } while (hi >= lo);
    data_021040ac[10] = mid;
    return n;
}
