extern int Script_GetSharedValue(int idx);
extern int ScriptObject_GetValue(void *base, int i);

int ScriptObject_ReadOperand(void *base, int mode, int val) {
    int r = 0;
    switch (mode) {
    case 1:
        if (val >= 0x20) {
            r = ScriptObject_GetValue(base, val - 0x20);
        } else {
            r = Script_GetSharedValue(val);
        }
        break;
    case 0:
        r = val;
        break;
    }
    return r;
}
