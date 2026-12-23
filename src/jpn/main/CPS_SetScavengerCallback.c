/* CPS_SetScavengerCallback: write u32 at data_0219ee28+0x0. */

extern char data_0219ee28[];

void CPS_SetScavengerCallback(void *p) {
    *(void **)data_0219ee28 = p;
}
