/* Replace the low two bits of the background control register. */
int Script_SetCameraLayerPriority(char *object) {
    volatile unsigned short *reg = (volatile unsigned short *)0x4000008;
    signed short priority = *(signed short *)(object + 0xc8);
    *reg = (unsigned short)((*reg & ~3) | priority);
    return 1;
}
