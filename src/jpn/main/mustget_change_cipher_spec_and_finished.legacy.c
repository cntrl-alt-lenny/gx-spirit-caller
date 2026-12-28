/* The next two records must be ChangeCipherSpec and a correct Finished: 0, else 1. */
#include "../game/cps.h"

int mustget_change_cipher_spec_and_finished(CpsSocket *socket) {
    if (parse_record(socket) != CPS_SSL_CHANGE_CIPHER) {
        return 1;
    }
    return (parse_record(socket) != CPS_SSL_FINISHED) ? 1 : 0;
}
