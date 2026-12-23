extern int data_0219ee3c;
extern void send_arprequest(int value);
extern void *inq_arpcache(int arg0);
extern void func_02091680(int duration);
void *arprequest(int value)
{
    unsigned int outer;
    unsigned int inner;
    for (outer = 0; outer < 8; outer++) {
        send_arprequest(value);
        for (inner = 0; inner < 20; inner++) {
            void *result;
            if (data_0219ee3c == 0) return 0;
            func_02091680(100);
            result = inq_arpcache(value);
            if (result != 0) return result;
        }
    }
    return 0;
}
