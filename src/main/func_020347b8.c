/* func_020347b8 — mode dispatch (1,2) */

extern int func_02032634(void);
extern int func_0201cfa0(void);
extern int func_02046ae0(void);
extern int data_0219b2dc;

int func_020347b8(void)
{
    switch (func_02032634()) {
    case 1:
        return func_0201cfa0();
    case 2:
        if (data_0219b2dc != 0) {
            if (func_02046ae0() >= 2)
                return 1;
        }
        return 0;
    }
    return 0;
}
