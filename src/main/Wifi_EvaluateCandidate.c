#include "game/wifi_link.h"
#include "game/wifi_session.h"

/* The library's question how well a server found fits (DwcEvaluateCallback); `arg` is the session.
 * Without a callback of the game all fit equally well. */
int Wifi_EvaluateCandidate(int serverIndex, void *arg) {
    WifiSession *session = arg;
    WifiRatingCallback callback = session->ratingCallback;
    int rating = 1;

    if (callback != 0) {
        rating = callback(serverIndex);
    }
    return rating;
}
