#ifndef OV004_SETUP_MESSAGES_H
#define OV004_SETUP_MESSAGES_H

/* The texts of the settings program, by their numbers in "msg/eng.bmg" and its translations.
 * A few have a blank where a digit is put in. */
enum {
    MSG_MOVE_NAME,                  /* the program sent to the other console, and what it is for */
    MSG_MOVE_INTRODUCTION,
    MSG_CANNOT_CONNECT,             /* to Nintendo's servers */
    MSG_SERVICE_ENDED,
    MSG_USB_NO_ANSWER,
    MSG_USB_NOT_FOUND,
    MSG_SETTINGS_INVALID,
    MSG_NO_ACCESS_POINT,
    MSG_NO_COMPATIBLE_ACCESS_POINT,
    MSG_WEP_KEY_WRONG,
    MSG_NO_IP_ADDRESS,
    MSG_NO_SERVER,
    MSG_AOSS_FAILED,
    MSG_0D,                         /* empty in English; the screens for WARPSTAR show it */
    MSG_SECURITY_NOT_SUPPORTED,
    MSG_NO_ACCESS_POINT_IN_RANGE,
    MSG_USB_NOT_IN_RANGE,
    MSG_USB_ALREADY_GRANTED,
    MSG_ID_ERASED,
    MSG_SERVER_BUSY,
    MSG_ACCESS_POINT_BUSY,
    MSG_CANNOT_JOIN,
    MSG_USB_NO_IP_ADDRESS,
    MSG_ERASE_ALL_ASK,
    MSG_ERASE_ALL_ASK_AGAIN,
    MSG_ERASE_ALL_DONE,
    MSG_MOVE_ABOUT,
    MSG_MOVE_WARNING,
    MSG_MOVE_WAIT,
    MSG_MOVE_ASK,
    MSG_MOVE_SENDING,
    MSG_MOVE_DONE,
    MSG_MOVE_FAILED,
    MSG_MOVE_REFUSED,
    MSG_AOSS_PRESS,
    MSG_AOSS_DONE,
    MSG_24,                         /* these three are for WARPSTAR, and empty in English */
    MSG_25,
    MSG_26,
    MSG_USB_INSERT,
    MSG_USB_GRANT,                  /* with this console's name */
    MSG_USB_DONE,
    MSG_2A,
    MSG_SAVED_TEST_NEXT,
    MSG_TESTING,
    MSG_TEST_DONE,
    MSG_TOP_MENU,                   /* from here on: the upper screen's */
    MSG_CONNECTION_MENU,
    MSG_MANUAL_SETUP,
    MSG_ABOUT_TEST,
    MSG_SLOT_MENU,
    MSG_SEARCHING,
    MSG_CHOOSE_ACCESS_POINT,
    MSG_WEP_KEY_NEEDED,
    MSG_ABOUT_AOSS,
    MSG_37,
    MSG_ABOUT_USB,
    MSG_OPTIONS_MENU,
    MSG_ABOUT_INFO,
    MSG_ABOUT_ERASE,
    MSG_ABOUT_MOVE,
    MSG_ENTER_WEP_KEY,
    MSG_ENTER_SSID,
    MSG_ENTER_IP_ADDRESS,
    MSG_ENTER_SUBNET_MASK,
    MSG_ENTER_GATEWAY,
    MSG_ENTER_PRIMARY_DNS,
    MSG_ENTER_SECONDARY_DNS,
    MSG_CHANGES_SAVED,
    MSG_EDIT_SETTINGS,
    MSG_ERASE_SLOT_ASK,
    MSG_SETTINGS_CORRECT_ASK,
    MSG_SAVE_ASK,
    MSG_TEST_NEXT
};

#endif
