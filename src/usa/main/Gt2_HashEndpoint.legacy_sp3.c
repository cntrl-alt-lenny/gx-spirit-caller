#include "../game/datagrams.h"

/* The quotient is in the low word of the result, the remainder in the high word. */
extern long long _u32_div_f(unsigned int dividend, unsigned int divisor);

/* The bucket for the connection that a table item points to. */
int Gt2_HashEndpoint(void *item, int bucketCount) {
    Gt2Connection *connection = *(Gt2Connection **)item;

    return (int)(_u32_div_f((unsigned int)connection->address * connection->port, bucketCount)
        >> 32);
}
