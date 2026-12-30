# Raspberry Pi IR Receiver and LED Replay

This C project listens to a demodulating IR receiver, flashes the green LED for one second when remote activity arrives, records the received mark/space envelope, and replays that envelope on a transistor-driven red LED.

The red flashes will not look exactly like the remote's IR transmission. A TSOP-style receiver demodulates the incoming signal: it detects the roughly 38 kHz carrier and outputs only the slower mark/space envelope. The capture therefore contains envelope timing, not individual carrier cycles. The red LED makes those marks visible, so it cannot reproduce the 38 kHz optical carrier or prove that the TV decoded a command.

On Raspberry Pi OS, build and run the checks with `make clean check`. Start live receiver indication with `sudo ./build/irled monitor`. Capture a button for five seconds with `sudo ./build/irled capture 5 captures/button.txt`, then replay the visible envelope with `sudo ./build/irled replay captures/button.txt`. The receiver uses BCM22; red and green LEDs use BCM23 and BCM24. The replay output uses BCM23 to switch the 2N2222 driving the red LED.

See [the wiring guide](docs/WIRING.md). Jenkins runs the same `make clean check` command.
