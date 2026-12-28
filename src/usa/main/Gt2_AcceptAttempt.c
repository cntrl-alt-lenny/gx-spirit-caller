/* Gt2_AcceptAttempt: minimal pass-through thunk to Gt2_AcceptConnection. */

extern int Gt2_AcceptConnection(void *p, void *src);

int Gt2_AcceptAttempt(void *p, void *arg1) {
    return Gt2_AcceptConnection(p, arg1);
}
