#include "../../game/wifi_error.h"

const WifiErrorMatcher gWifiErrorTextMatchers[] = {
    Wifi_IsErrorForText0,
    Wifi_IsErrorCode20108,
    Wifi_IsErrorCode20110,
    Wifi_MatchesErrorText3,
    Wifi_IsErrorForText4,
    Wifi_IsErrorForText5,
    Wifi_IsErrorCode500xx,
    Wifi_IsErrorCode20101Or23xxx,
    Wifi_IsErrorCode51200To51299,
    Wifi_MatchesErrorText9,
    Wifi_IsErrorForText10,
    Wifi_IsError31000To31999,
    Wifi_MatchAnyError,
};
