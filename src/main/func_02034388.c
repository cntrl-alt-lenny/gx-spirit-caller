struct Arg {
    char _pad0[0x34];
    int field_34;
    int field_38;
    int field_3c;
    char field_40[1];
};

extern void *func_0203268c(void);
extern int  func_020338f8(void *);
extern void *func_02031eac(void);
extern int  func_020321b0(void *a, void *dst, int capacity);
extern int  Link_GetLocalPlayerId(void);
extern int  func_02033858(void);
extern int  func_02033944(void *obj, int field_3c, void *buf40, int f38);

void func_02034388(struct Arg *arg0, int arg1) {
    int chk;
    arg0->field_34 = 0;
    chk = func_020338f8(func_0203268c());
    if (chk == 0) return;

    if (arg0->field_3c != 0) goto L_6c;
    {
        void *a = func_02031eac();
        arg0->field_38 = func_020321b0(a, arg0->field_40, arg1);
    }
    if (arg0->field_38 == 0) goto L_6c;
    if (Link_GetLocalPlayerId() != 0) {
        arg0->field_3c = 1;
        goto L_6c;
    }
    func_0203268c();
    arg0->field_3c = func_02033858();

L_6c:
    {
        int f38 = arg0->field_38;
        if (f38 != 0) {
            int result;
            void *a = func_0203268c();
            result = func_02033944(a, arg0->field_3c, arg0->field_40, f38);
            arg0->field_3c = arg0->field_3c & ~result;
        }
    }

    arg0->field_34 = 1;
}
