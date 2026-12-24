extern void ErrorScreen_Show(int code);

/* Reports error 1, then halts. */
void ErrorScreen_HaltOnRead(void) {
    ErrorScreen_Show(1);
    for (;;) {
    }
}
