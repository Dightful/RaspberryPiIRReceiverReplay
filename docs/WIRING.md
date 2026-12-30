# Wiring

Keep all components and jumper wires on their own side of the breadboard centre channel.

## IR receiver

Wire the TSOP4438 receiver's supply pin to 3.3 V through the existing 100 ohm resistor, its ground pin to Pi ground, and its output pin to BCM GPIO22 (physical pin 15). Add the 0.1 uF bypass capacitor between receiver supply and ground if available. Confirm the receiver's pin order against its datasheet before powering it; front-view pin order varies by part.

## Green activity LED

Connect BCM GPIO24 (physical pin 18) through a 330 ohm resistor to the green LED anode. Connect the LED cathode to ground. The program lights it for one second after detected receiver activity.

## Red replay LED and 2N2222

Connect 5 V through the red LED's current-limiting resistor (330 ohm) to the red LED anode. Connect the LED cathode to the 2N2222 collector. Connect the emitter to ground. Connect BCM GPIO23 (physical pin 16) through the 2.2 kohm base resistor to the transistor base. Share Pi ground with the receiver and LEDs. Check the pinout for the exact 2N2222 package before wiring: pin order can differ among manufacturers.

The captured receiver envelope is replayed on this red LED. It shows mark/space timing; it does not recreate the original IR carrier.
