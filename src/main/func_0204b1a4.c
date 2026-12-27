/* func_0204b1a4: sequential GsServer_GetIntField(self, key, flags) probes; each
 * -1 result early-returns 0. The 4th key (data_ff9ac) special-cases: if the
 * -1 probe misses, re-probe with flags 0 and return 0 on a 0 result. Final
 * probe value (data_ff980, flags 0) is the tail return. */

extern char data_020ff980[];
extern char data_020ff988[];
extern char data_020ff994[];
extern char data_020ff9a0[];
extern char data_020ff9ac[];
extern char data_020ff9b8[];
extern int GsServer_GetIntField(void *self, void *name, int fallback);

int func_0204b1a4(void *self) {
    if (GsServer_GetIntField(self, data_020ff988, -1) == -1) return 0;
    if (GsServer_GetIntField(self, data_020ff994, -1) == -1) return 0;
    if (GsServer_GetIntField(self, data_020ff9a0, -1) == -1) return 0;
    if (GsServer_GetIntField(self, data_020ff9ac, -1) == -1) {
        if (GsServer_GetIntField(self, data_020ff9ac, 0) == 0) return 0;
    }
    if (GsServer_GetIntField(self, data_020ff9b8, -1) == -1) return 0;
    return GsServer_GetIntField(self, data_020ff980, 0);
}
