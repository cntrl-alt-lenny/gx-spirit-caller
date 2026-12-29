/* Sound_ClearListenerFlags: clear byte at global+0xef. */

extern char gSound[];
void Sound_ClearListenerFlags(void) {
    gSound[0xef] = 0;
}
