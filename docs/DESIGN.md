# Design and troubleshooting

## Data flow

The remote modulates infrared light. A compatible demodulating receiver produces an active-low envelope on its output. Linux timestamps the GPIO edges. The capture adapter converts the timestamps to microseconds and the NEC decoder measures the intervals. A decoded address and command select an action. The controller sends the resulting state to the GPIO output adapter.

The memory output implements the same interface as the GPIO adapter. Tests can therefore exercise the controller and command line without a Pi. The controller records its new state only after the output write succeeds.

## GPIO interface

The adapter opens a GPIO character device and requests line handles using Linux ioctl calls. The kernel manages the pins. A two-line output request starts with both lines low. The adapter attempts to turn them off before closing the handle. Pin state after release depends on the kernel and board configuration. A hardware pull-down can help keep an optional transistor off while its input is floating.

The C helper in `tests/gpio_abi.c` prints sizes and ioctl values from the Linux headers. The Linux-only Python test compares those with the ctypes definitions. This checks the interface layout on the machine running the test. It does not verify wiring or signal timing.

The v1 interface is deprecated. The program assumes Linux ARM or x86 generic ioctl encoding. The original Pi B+ uses BCM GPIO offsets on its primary chip. Check the device and line ownership on your actual system. A different board may require different chip and line offsets.

## Decoder behaviour

The decoder searches for a low leader and a high space, then measures 32 low/high bit pairs. It checks the command and its complement. Addresses are shown as the raw 16-bit little-endian address field. It accepts standard and extended NEC addresses. It ignores short repeat frames and discards malformed or incomplete frames. Some remotes send full frames repeatedly, so holding a button can still repeat an action.

The decoder uses tolerant fixed timing windows. It does not support every IR protocol, validate the trailing stop pulse, or guarantee lossless capture. The CSV format stores a timestamp in microseconds and the level after each edge.

## Troubleshooting

| Symptom | Checks |
|---|---|
| GPIO device missing | Confirm the target is Raspberry Pi OS on the Pi and inspect `ls /dev/gpiochip*`. Use `--chip` if the primary GPIO device has a different name. |
| Permission denied | Run the hardware command with `sudo python3` from the repository root if needed. |
| Device or resource busy | Check whether the previous LED overlay owns the line. Use an unused GPIO and the corresponding line option. |
| LED stays dark | Check LED polarity, resistor placement, ground continuity and the physical pin numbers with power disconnected. |
| Capture has only the header | Verify the receiver identity, supply and output wiring. Aim the remote at the receiver and briefly press a button. |
| Edges exist but no decoded frames | Check for a compatible carrier and NEC protocol, noise, missing edges or timing loss. Try a short capture with the remote closer. |
| Mapping tool rejects a file | Inspect the decoded codes. Capture only one button per file and choose four distinct buttons. |
| Jenkins skips or fails the ABI check | Use a Linux agent with a C compiler and Linux UAPI headers. Inspect the Test stage console. |

## References

- [Linux GPIO character device API v1](https://docs.kernel.org/userspace-api/gpio/chardev_v1.html)
- [Raspberry Pi hardware documentation](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html)
- [Vishay IR receiver circuit description](https://www.vishay.com/docs/80069/circuitdescription.pdf)
