/* SOC_CleanUpSockets: minimal pass-through thunk to SOCL_Cleanup; its callers use the result. */

extern int SOCL_Cleanup(void);

int SOC_CleanUpSockets(void) {
    return SOCL_Cleanup();
}
