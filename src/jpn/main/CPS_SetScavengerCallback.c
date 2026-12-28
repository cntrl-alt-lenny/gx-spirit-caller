/* CPS_SetScavengerCallback: write u32 at gCpsScavengerCallback+0x0. */

extern char gCpsScavengerCallback[];

void CPS_SetScavengerCallback(void *p) {
    *(void **)gCpsScavengerCallback = p;
}
