; Uninitialised variables for the card list packs, saving and gOv006_CardStore.

        .bss

        .global gOv006_CardListPackTexts
gOv006_CardListPackTexts:
        .space 0xc
        .global gOv006_ClearSave
gOv006_ClearSave:
        .space 0xc
        .global gOv006_ClearSave_Request
gOv006_ClearSave_Request:
        .space 0xc
        .global gOv006_ClearSaveTexts
gOv006_ClearSaveTexts:
        .space 0x3c
        .global gOv006_Order
gOv006_Order:
        .space 0x8
        .global gOv006_SortOrders
gOv006_SortOrders:
        .space 0xc
        .global gOv006_CardStoreDestructor
gOv006_CardStoreDestructor:
        .space 0xc
        .global gOv006_Filters
gOv006_Filters:
        .space 0x2
        .global gOv006_Filters_Frame
gOv006_Filters_Frame:
        .space 0x2
        .global gOv006_Filters_Level
gOv006_Filters_Level:
        .space 0x2
        .global gOv006_Filters_Attribute
gOv006_Filters_Attribute:
        .space 0x2
        .global gOv006_Filters_Type
gOv006_Filters_Type:
        .space 0x2
        .global gOv006_Filters_Icon
gOv006_Filters_Icon:
        .space 0x2
        .global gOv006_Filters_Genre
gOv006_Filters_Genre:
        .space 0x3c
