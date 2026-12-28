extern int gGsKeyNames[];

void GsReport_RegisterKeyName(int idx, int val) {
    if (idx < 0x32 || idx > 0xfe) {
        return;
    }
    gGsKeyNames[idx] = val;
}
