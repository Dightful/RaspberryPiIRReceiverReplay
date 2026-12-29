# IR Remote LED

Raspberry Pi B+ embedded project written in C. The red LED follows each transmitted IR mark; the green LED flashes when the receiver reports an edge during the send. This confirms received IR activity, not that the TV decoded or accepted the command.

Build and run the simulator and unit checks with `make clean check` on Linux or Raspberry Pi OS. The hardware command `sudo ./build/irled sony-power` sends a sample Sony SIRC 12-bit power command at 40 kHz. Configure `dtoverlay=gpio-ir-tx,gpio_pin=18` in the Pi boot config first. The receiver input uses BCM22; LEDs use BCM23 and BCM24.

See [wiring](docs/WIRING.md), [datasheet](docs/DATASHEET.md), and [the three PR plan](docs/THREE-PRS.md). Jenkins runs the same `make clean check` command.
