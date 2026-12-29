# IR Remote LED Lab

Raspberry Pi B+ embedded project written in C. The GPIO adapter uses Linux GPIO character devices. Defaults are red BCM23, green BCM24, IR input BCM22 and IR transmitter PWM BCM18 through the Linux LIRC driver.

Build and run the simulator on a C11 compiler with Make.

```sh
make
./build/irled simulate red green off toggle
make test
```

On Raspberry Pi OS, `./build/irled gpio red green off` drives the physical LEDs. `sony-power` sends a Sony SIRC 12-bit power frame at 40 kHz through `/dev/lirc0`; `send-confirm captures/power.txt` replays a captured command. During either transmission, the red LED follows the IR mark/space envelope: it lights for each carrier burst and goes dark in each space. It does not blink at the 40 kHz carrier frequency. Configure the Linux `gpio-ir-tx` overlay on BCM18 first. See [wiring](docs/WIRING.md), [datasheet](docs/DATASHEET.md) and [one-day plan](docs/DAY-PLAN.md). Jenkins runs `make clean check` on Linux.

The receiver marking appears to be V4438 and must be confirmed before wiring. The transmitter is a Vishay TSAL6400. The wiring guide gives a 100 Ω series resistor and 2N2222 driver. Sony TV model variations may use different IR commands. Verify the power command against your particular Bravia and its original remote before relying on it.

Five branch names are retained for the GitHub exercises. Create pull requests in the order in [the GitHub guide](docs/GITHUB-JENKINS.md).
