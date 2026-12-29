#include "../../game/network_text.h"

char gDwcHttpPostRequestFormat[84] =
    "POST /%s HTTP/1.0\r\n"
    "Content-type: application/x-www-form-urlencoded\r\n"
    "Host: %s\r\n\r\n";
