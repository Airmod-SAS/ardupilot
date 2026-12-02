# AIRDRONE FC-1H562 Flight Controller

The AIRDRONE FC-1H562 is a flight controller designed and produced by Airmod.
Its ArduPilot board name is `AirdroneFC1H562`.

## Features

- STM32H562RIT6 microcontroller (Cortex-M33 at 250 MHz, 2 MB flash, 640 kB RAM)
- LSM6DSK320X IMU (LSM6DSV driver)
- DPS368 barometer
- AT7456E OSD
- MicroSD card slot
- 6 UARTs plus USB
- 10 PWM outputs (8 motors, 1 servo, 1 LED strip)
- 1 I2C bus for an external GPS/compass
- Battery voltage, current and analog RSSI inputs
- Buzzer and camera control outputs
- SWD and USB DFU (BOOT0 button)

There is no onboard compass, no CAN and no SPI flash.

## UART Mapping

All UARTs are DMA-enabled.

- SERIAL0 -> USB
- SERIAL1 -> USART1 (MSP DisplayPort, DJI Air Unit / HD VTX connector)
- SERIAL2 -> USART2 (RC input)
- SERIAL3 -> USART3 (camera, no default protocol)
- SERIAL4 -> UART4 (ESC telemetry; extra UART pads, RX4 also on the ESC2 pads)
- SERIAL5 -> UART5 (ESC telemetry; extra UART pads, RX5 also on the ESC1 connector)
- SERIAL6 -> USART6 (GPS)

## RC Input

RC input is on USART2 (SERIAL2) and supports all ArduPilot serial receiver protocols.

- The SBUS pad is inverted in hardware and wired to RX2: no inversion is needed in software.
- The SBUS pad and the RX2 pin of the receiver pads share the same MCU pin: use one or the other.
- CRSF, FPort and SRXL2 also need TX2.
- PPM is not supported.

## OSD Support

The onboard analog OSD uses `OSD_TYPE` 1 (MAX7456 driver).
DisplayPort OSD is available at the same time on the HD VTX connector (SERIAL1): set `OSD_TYPE2` = 5.

## VTX Support

The HD VTX connector supports a DJI Air Unit or another DisplayPort VTX, on SERIAL1.
Check the supply voltage of that connector (9 V) before connecting a device that needs 5 V.

## PWM Output

The board supports up to 10 PWM outputs:

- outputs 1-4 on the ESC1 connector;
- outputs 5-8 on the ESC2 pads;
- output 9 on the servo pad;
- output 10 on the LED strip pad.

Outputs 1-8 support DShot and bi-directional DShot. Output 9 supports PWM only. Output 10 can be used as a serial LED output.

The outputs are in groups. Every output of a group must use the same protocol and rate:

- Group 1 (TIM4): 1, 2, 6
- Group 2 (TIM3): 3, 4
- Group 3 (TIM8): 5
- Group 4 (TIM2): 7, 8, 10
- Group 5 (TIM12): 9

If output 10 is used for a serial LED strip, outputs 7 and 8 can only be used as serial LED outputs too.
For bi-directional DShot, `SERVO_BLH_BDMASK` must cover every active output of a group.

## Battery Monitoring

The board has a voltage divider (scale 11.0) and a current input on the ESC1 connector.

The default battery parameters are:

- `BATT_MONITOR` 4
- `BATT_VOLT_PIN` 10
- `BATT_CURR_PIN` 11
- `BATT_VOLT_MULT` 11.0
- `BATT_AMP_PERVLT` 17.0

The current scale depends on the ESC: set `BATT_AMP_PERVLT` from the ESC current sensor output.

## RSSI

Analog RSSI is on pin 8 (`RSSI_ANA_PIN` 8).

## Compass

There is no onboard compass. An external compass can be connected to the I2C pins of the GPS connector.

## GPIOs

- Camera control: GPIO 81
- Buzzer: GPIO 80
- Status LED: GPIO 90

## Loading Firmware

The board ID is 9562.

Build the firmware with:

```bash
./waf configure --board AirdroneFC1H562
./waf copter
```

The first installation uses USB DFU. Hold the BOOT0 button while plugging in USB, then flash `arducopter_with_bl.hex` (converted to binary for `dfu-util`) at `0x08000000`.
Later updates use the `*.apj` file with any ArduPilot ground station.
