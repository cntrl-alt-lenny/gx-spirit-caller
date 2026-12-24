extern void ErrorScreen_Show(int code);

/* Reports error 4, then halts. */
void ErrorScreen_HaltOnWrite(void) {
    ErrorScreen_Show(4);
    for (;;) {
    }
}
