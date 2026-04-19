![Static Badge](https://img.shields.io/badge/MCU-ATmega328-green "MCU:ATmega328")
![Static Badge](https://img.shields.io/badge/BOARD-Arduino-green "BOARD:Arduino")
![Static Badge](https://img.shields.io/badge/DISPLAY-Decca_DME-green "DISPLAY:Decca DME")

# DME_Demo #

This Arduino sketch demonstrates a Decca DME (Distance Measuring Equipment) display.
The display is a mechanical counter similar to a tape counter or odometer driven by
a three-phase 28V stepper motor.
The counter has three digits.
Feedback on the counter position is given by a syncho transmitter geared to the
counter and motor mechanism (presently unused).
Motor speed and direction is controlled by a potentiometer connected to the Arduino.

In addition to the motor, the DME has an incandescent filament lamp and a mechanical
solenoid-operated "out-of-service" indicator bar.
The code energises the solenoid to lift the bar,
and has a second pot to control the brightness of the lamp.

The 28V stepper motor, lamp, and solenoid are connected to a ULN2003 darlington driver.

## User Controls ##

An analog potentiometer allows the user to set the speed of the stepper motor,
both forwards and backwards.
Another pot controls the brightness of the lamp.

The LED will light to indicate when the speed pot is in the central "stop" position.

### Pinout ###

| Arduino | Signal     | ULN2003 | Pots    | LED     |
|---------|------------|---------|---------|---------|
| D2      | STOP       |         |         | Anode   |
| D3      | LAMP       |         |         |         |
| D8      | SOLENOID   |         |         |         |
| D10     | PHASE1     |         |         |         |
| D11     | PHASE2     |         |         |         |
| D12     | PHASE3     |         |         |         |
| A0      | SPEED      |         | Wiper 1 |         |
| A1      | BRIGHTNESS |         | Wiper 2 |         |
| GND     | GND        | GND 8   | Track   | Cathode |
| +5V     | Vcc        | Vcc 9   | Track   |         |

There's a 330&Omega; resistor in series with the LED.

The connector on the back of the DME is a Vernitron Corp. 11DRQ-AA3-JO.

| DME J601 | Function      |
|----------|---------------|
| A        | n/c           |
| B        |               |
| C        |               |
| D        |               |
| E        |               |
| F        | Lamp -        |
| G        | Motor coil 1  |
| H        | Motor coil 2  |
| J        | Motor coil 3  |
| K        | Solenoid -    |
| L        | n/c           |
| M        | n/c           |
| N        |               |
| P        | Lamp +28V     |
| R        | Solenoid +28V |
| S        |               |
| T        | 22&Omega; resistor  |
| U        | n/c           |

Note that there is no pin 'I', 'O', or 'Q'.

## TODO ##

Drive the motor using sinewaves instead of square waves.
This may make it run more quietly.
The three connections to the Arduino need to be moved to PWM-capable pins for this to work.

