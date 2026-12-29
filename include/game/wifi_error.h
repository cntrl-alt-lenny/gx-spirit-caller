#ifndef GAME_WIFI_ERROR_H_
#define GAME_WIFI_ERROR_H_

typedef int (*WifiErrorMatcher)(int, int);
extern const WifiErrorMatcher gWifiErrorTextMatchers[];

extern int Wifi_IsErrorForText0(int, int);
extern int Wifi_IsErrorCode20108(int, int);
extern int Wifi_IsErrorCode20110(int, int);
extern int Wifi_MatchesErrorText3(int, int);
extern int Wifi_IsErrorForText4(int, int);
extern int Wifi_IsErrorForText5(int, int);
extern int Wifi_IsErrorCode500xx(int, int);
extern int Wifi_IsErrorCode20101Or23xxx(int, int);
extern int Wifi_IsErrorCode51200To51299(int, int);
extern int Wifi_MatchesErrorText9(int, int);
extern int Wifi_IsErrorForText10(int, int);
extern int Wifi_IsError31000To31999(int unused, int errorCode);
extern int Wifi_MatchAnyError(int, int);

#endif
