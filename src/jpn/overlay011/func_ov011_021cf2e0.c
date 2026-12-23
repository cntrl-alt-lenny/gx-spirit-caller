extern unsigned int func_ov011_021d0f38(int arg0);
extern int func_ov011_021d0f64(int arg0);

int func_ov011_021cf2e0(int arg0) {
    if (func_ov011_021d0f38(arg0) == 1) {
        switch (func_ov011_021d0f64(arg0)) {
        case 1:
        case 3:
            return 1;
        }
    }
    return 0;
}
