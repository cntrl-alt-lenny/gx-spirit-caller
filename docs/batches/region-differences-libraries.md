# Regional differences: libraries

Part of [`region-differences.md`](region-differences.md). Names, addresses and offsets are the European ones; those of USA and JPN follow in brackets where they differ.

## Libraries

- **Wi-Fi matchmaking (DWC):** EUR has a different version. Its match record (`func_020498f0`, `0204987c`) has 8 more bytes
  behind the 32 words at 0xf4, so members from 0x17c (0x174) on lie 8 bytes higher. In the object at `data_0219daec`
  (`data_0219da0c`) the record lies at 0x354, so everything from 0x4d0 (0x4c8) on moves; our code first uses 0x4f4 (0x4ec).
  In the session object it is 0xdfc (0xdf4). `src/usa/game/dwc_match.h` has the record with USA and JPN numbers.
- **SDK wait loop:** `PMi_WaitBusy` (`0209b3b0`) polls when interrupts are off in EUR, when the processor is in interrupt
  mode elsewhere.
- **Failed read in a wireless transfer:** `func_020a0e9c` (`020a0da8`) fills a block of the cache. After a failed read EUR
  sets the start to 0 and the state to 2, as after a good one, so `func_020a553c` takes the block for good data. USA and JPN
  halt for ever (`func_02093b08`).
- **Memory:** `func_02092a5c` (`02092974`): main memory's free area starts at 0x022d2980 in EUR, at 0x022d28a0 elsewhere.

## Not a difference

- `func_0203301c`: a tool paired it with the wrong one of eight setters that differ only by an offset.
- `func_02043d3c` (`02043cec`): 0x02002200 is a command word. In EUR a function happens to lie at that number.
