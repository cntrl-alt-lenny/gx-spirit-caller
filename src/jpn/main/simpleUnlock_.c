/* simpleUnlock_: clear first int. */

void simpleUnlock_(void *arg) {
    int *p = arg;

    *p = 0;
}
