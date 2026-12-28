struct Gt2Connection;
extern void Gt2_RejectConnection(struct Gt2Connection *connection, char *message, int size);

void Gt2_RejectAttempt(void *p,char *message, int length) {
    Gt2_RejectConnection(p, message, length);
}
