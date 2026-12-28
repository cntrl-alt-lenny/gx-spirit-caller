#include "../game/wifi_session.h"

extern int Dwc_GetErrorDetails(int *errorCode, int *errorType);

/* Keeps the library's first error and tells the game about it, once. Returns the error, or 0. */
int Wifi_CaptureError(WifiSession *session) {
    int errorCode;
    int errorType;
    int error;

    if (session->error != 0) {
        return session->error;
    }
    error = Dwc_GetErrorDetails(&errorCode, &errorType);
    if (error == 0) {
        return 0;
    }
    session->error = error;
    session->errorCode = errorCode;
    session->errorType = errorType;
    if (session->errorCallback != 0) {
        session->errorCallback(error, errorCode, errorType);
    }
    return error;
}
