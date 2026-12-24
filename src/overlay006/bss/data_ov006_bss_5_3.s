; Two menu items, both 0, and the destructor of the menu: variables without a value at the start.

        .bss

        .global gOv006_TradeCardItems
gOv006_TradeCardItems:
        .space 0x2
        .global gOv006_FusionCardItems
gOv006_FusionCardItems:
        .space 0x2
        .global gOv006_PopupDestructor
gOv006_PopupDestructor:
        .space 0xc
