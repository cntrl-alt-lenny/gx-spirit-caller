void func_02076178(unsigned char *p)
{
    int n = 8;

    do {
        unsigned char v = (unsigned char)(*--p + 1);
        *p = v;
        if (v != 0)
            return;
    } while (--n != 0);
}
