struct Gt2Connection;
extern int Gt2_BeginReliableMessage(struct Gt2Connection *connection, int type, int size,
        int *isClosed);
struct Gt2Connection;
extern int Gt2_SendLastQueuedMessage(struct Gt2Connection *connection);

int Gt2_SendAcceptance(void *a0) {
    int local;

    if (Gt2_BeginReliableMessage(a0, 4, 7, &local) == 0) {
        return 0;
    }
    if (local != 0) {
        return 1;
    }
    return Gt2_SendLastQueuedMessage(a0) != 0;
}
