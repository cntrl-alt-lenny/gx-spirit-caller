; Cluster A cross-region apply (brief 169) — jpn ov000 module.
; mwasmarm syntax + dsd LCF auto-routing per brief 116.
; 28 .bss symbols.

        .bss

        .global gOv000_Camera
gOv000_Camera:
        .space 0x4
        .global gOv000_DefaultCamera
gOv000_DefaultCamera:
        .space 0x148
        .global gOv000_BlockList
gOv000_BlockList:
        .space 0x4
        .global gOv000_Screens
gOv000_Screens:
        .space 0x10
        .global gOv000_ScreenWindows
gOv000_ScreenWindows:
        .space 0x48
        .global gOv000_Fade
gOv000_Fade:
        .space 0x4
        .global gOv000_Story
gOv000_Story:
        .space 0x8
        .global gOv000_Story_Background
gOv000_Story_Background:
        .space 0x30
        .global gOv000_Story_Window
gOv000_Story_Window:
        .space 0x4
        .global gOv000_Story_IconCells
gOv000_Story_IconCells:
        .space 0x4
        .global gOv000_Story_Icons
gOv000_Story_Icons:
        .space 0x38
        .global gOv000_Story_Cursors
gOv000_Story_Cursors:
        .space 0x8
        .global gOv000_WindowButtons
gOv000_WindowButtons:
        .space 0x30
        .global gOv000_Story_WindowLabel
gOv000_Story_WindowLabel:
        .space 0x24
        .global gOv000_Story_ChoicesCopy
gOv000_Story_ChoicesCopy:
        .space 0xb8
        .global gOv000_BackButtons
gOv000_BackButtons:
        .space 0x58
        .global gOv000_Story_TextState
gOv000_Story_TextState:
        .space 0xd0
        .global gOv000_BackgroundColours
gOv000_BackgroundColours:
        .space 0x200
        .global gOv000_ShiftedColours
gOv000_ShiftedColours:
        .space 0x200
        .global gOv000_ScriptWork
gOv000_ScriptWork:
        .space 0x4
        .global gOv000_PackNamesWork
gOv000_PackNamesWork:
        .space 0xc
        .global gOv000_CardDataWork
gOv000_CardDataWork:
        .space 0x3c
        .global gOv000_Script
gOv000_Script:
        .space 0xfb4
        .global gOv000_Script_StateFromWorkBase
gOv000_Script_StateFromWorkBase:
        .space 0x4c
        .global gOv000_Script_StateBase
gOv000_Script_StateBase:
        .space 0xf40
        .global gOv000_LevelBases
gOv000_LevelBases:
        .space 0x4c
        .global gOv000_Portraits
gOv000_Portraits:
        .space 0x140
        .global gOv000_ScriptTexts
gOv000_ScriptTexts:
        .space 0x8
