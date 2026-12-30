# Raspberry Pi IR Receiver and LED Replay

A small C and electronics project that connects a Raspberry Pi to an infrared remote control. The Pi receives a button press through a demodulating IR receiver, records the timing envelope, and plays that timing back on a visible red LED. A green LED gives a short indication when IR activity is detected.

This project demonstrates low-level C, Linux GPIO event handling, timing and file I/O, basic transistor switching, hardware/software integration, Git branching and pull requests, and Jenkins continuous integration.

## What it does

1. The TSOP4438 receiver detects the modulated IR light from a remote and produces a digital output on GPIO22.
2. `monitor` watches both edges of that output. When activity arrives, the green LED turns on for one second.
3. `capture` records durations between receiver edges in microseconds. Each record is marked `M` for an active IR mark or `S` for a space.
4. `replay` reads those records and switches the transistor-driven red LED on for marks and off for spaces.

The red LED does not reproduce the remote's full optical signal. The receiver demodulates the roughly 38 kHz carrier and exposes the slower mark/space envelope. The saved capture contains that envelope, not individual carrier cycles; the red LED makes the envelope visible. This is a timing demonstration, not a replacement IR transmitter, and it does not confirm that a TV decoded the original remote command.

## Breadboard

The photos show the assembled breadboard from two angles. Parts are kept on their own side of the centre channel.

![Breadboard overview](docs/images/breadboard-overview.jpg)

![Breadboard detail](docs/images/breadboard-detail.jpg)

See [docs/WIRING.md](docs/WIRING.md) for the connection list. Confirm the pin order of the exact receiver and 2N2222 package against their datasheets before wiring.

### Main parts

| Part | Role |
| --- | --- |
| Raspberry Pi B+ and T-Cobbler | Runs the C program and connects GPIO to the breadboard. |
| TSOP4438 IR receiver | Demodulates remote-control IR and sends its active-low envelope to BCM GPIO22. |
| Green LED and 330 Ω resistor | Indicates receiver activity; BCM GPIO24 lights it for one second. |
| Red LED and 330 Ω resistor | Visually replays captured marks; its current is switched by a 2N2222. |
| 2N2222 NPN transistor and 2.2 kΩ base resistor | Lets BCM GPIO23 control the red LED current through the transistor. |
| 100 Ω receiver supply resistor | Series supply element used in the receiver wiring. |
| 0.1 µF capacitor (optional) | Bypasses receiver supply noise between supply and ground. |
| Breadboard jumpers and common ground | Connect the circuit and provide a shared reference. |

## Build and use

Run these commands on Raspberry Pi OS from the repository root. The program needs permission to access GPIO, so the hardware commands use `sudo`.

```sh
make clean check
sudo ./build/irled monitor
```

Stop `monitor` with Ctrl+C. To capture and replay a button press:

```sh
mkdir -p captures
sudo ./build/irled capture 5 captures/button.txt
sudo ./build/irled replay captures/button.txt
```

The capture file is plain text, one mark or space duration per line, for example:

```text
M 600
S 1200
M 580
S 45000
```

`make clean check` builds the executable with strict C11 warnings enabled, runs the LED/controller state tests and waveform parser tests, then runs the simulator. Capturing and replaying a physical remote signal require the Raspberry Pi and wired hardware; Jenkins does not exercise the physical circuit.

## Software structure

- `src/main.c` implements the command-line interface and coordinates monitoring, capture, replay, and simulation.
- `src/gpio.c` and `src/gpio.h` claim Raspberry Pi GPIO lines and read kernel edge events from the Linux GPIO character-device interface.
- `src/waveform.c` and `src/waveform.h` parse and validate captured mark/space durations before replay.
- `src/irled.c` and `src/irled.h` hold the LED action and state logic separately from the hardware access layer.
- `tests/test_core.c` checks action parsing, state updates, failed writes, and indication state.
- `tests/test_waveform.c` checks valid and malformed capture records.
- `Makefile` provides repeatable build and check targets.

The project is written in C, so it does not use C++ classes or inheritance. It does group state in structs and separate interfaces from implementations; the controller also accepts a write callback, which keeps its state logic testable without GPIO hardware. This shows the practical value of encapsulation and interface boundaries in a procedural language.

## Jenkins continuous integration

Jenkins runs in a Docker container on the development machine. The `Jenkinsfile` defines a pipeline that checks out the configured Git revision and runs `make clean check` on a Jenkins agent. The project job is configured to poll the GitHub `main` branch every five minutes, so a change pushed to `main` is picked up and checked automatically.

The Jenkins screenshots below show the job on the dashboard and a successful pipeline run. The console includes compilation, both C test programs, the simulator output, and the final successful result.

![Jenkins project dashboard](docs/images/jenkins-dashboard.png)

![Successful Jenkins pipeline console output](docs/images/jenkins-successful-build.png)

Jenkins validates the software build and automated checks. It does not deploy the executable to the Pi or test the receiver, LEDs, or transistor electrically.

## Engineering practices demonstrated

- **Low-level C and device interaction:** Uses Linux GPIO edge events, timestamps, GPIO output requests, bounded waveform parsing, and explicit resource cleanup.
- **Hardware fundamentals:** Connects receiver output, GPIO, LEDs, resistors, a transistor switch, supply decoupling, and shared ground; the wiring guide records the circuit assumptions.
- **Testing and maintainability:** Separates waveform parsing and LED state logic from Linux GPIO operations so core behavior can be checked without the physical circuit.
- **Git workflow:** Develops changes on focused branches and integrates them through pull requests and merges, keeping the project history reviewable.
- **Continuous integration:** Uses a Docker-hosted Jenkins pipeline to build and run automated checks against the main branch.
- **Debugging and learning:** Iterates between software output and physical tests, and documents the distinction between the IR carrier and the receiver's demodulated envelope.

The project is a learning-scale driver and utility exercise. It emphasizes observable behavior, clear interfaces, and repeatable checks rather than claiming production-grade hardware support.
