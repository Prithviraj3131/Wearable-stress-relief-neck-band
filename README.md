# Smart Stress Relief Band

A simple wearable project using an ESP32 and a MAX30102 PPG sensor to measure heart rate and give vibration feedback when the heart rate goes above a certain level.

## About

The idea behind this project is to make a small wearable band that can monitor a person's heart rate and provide haptic feedback when the heart rate becomes high.

The MAX30102 sensor reads the pulse from the finger and sends the data to the ESP32. The ESP32 calculates the BPM and average BPM. If the average BPM goes above 75, a coin vibration motor is turned on.

The motor is controlled using a transistor since the ESP32 GPIO cannot directly drive the motor.

## Components

* ESP32 DevKit V1
* MAX30102 PPG sensor
* Coin vibration motor
* NPN transistor
* Resistor
* 3.7V Li-ion battery
* Switch
* Connecting wires

## Connections

### MAX30102 to ESP32

```text
MAX30102       ESP32
---------------------
VIN     →      3V3
GND     →      GND
SDA     →      GPIO 21
SCL     →      GPIO 22
```

### Vibration Motor

The motor is connected through an NPN transistor.

```text
Battery +
    |
    |
  Motor
    |
    |
Collector
    |
Transistor
    |
Emitter
    |
   GND

GPIO 18
   |
 Resistor
   |
Base of transistor
```

The motor is powered from the battery and the ESP32 GPIO is only used to control the transistor.

### Battery

```text
Battery +  → ESP32 VIN
Battery -  → ESP32 GND
```

## How it works

The MAX30102 measures the changes in infrared light caused by blood flow.

The ESP32 reads the sensor data and uses the `heartRate` library to detect heartbeats.

The program calculates the BPM and stores the latest four readings to calculate an average.

The current motor condition is:

```cpp
if (fingerPresent && beatAvg > 75) {
    ledcWrite(MOTOR_PIN, 120);
} else {
    ledcWrite(MOTOR_PIN, 0);
}
```

So when the average BPM is above 75, the motor vibrates. When it falls to 75 or below, the motor stops.

## Libraries

The following libraries are required:

* MAX30105
* heartRate

`Wire` is also used for I2C communication.

Install the libraries from the Arduino IDE Library Manager.

## Pins Used

```text
MAX30102 SDA → GPIO 21
MAX30102 SCL → GPIO 22
Motor        → GPIO 18
```

## Running the project

1. Install Arduino IDE.
2. Install the ESP32 board package.
3. Install the required MAX30105 library.
4. Connect the MAX30102 to the ESP32.
5. Connect the motor through the transistor.
6. Open the `.ino` file in Arduino IDE.
7. Select the ESP32 board and the correct COM port.
8. Upload the code.
9. Open Serial Monitor at **9600 baud**.
10. Place your finger on the MAX30102.

You should see output similar to:

```text
Initializing MAX30102...
Place your finger on the sensor

IR=45231 BPM=72.45 Avg BPM=70
IR=46120 BPM=73.10 Avg BPM=71
IR=47321 BPM=76.20 Avg BPM=74
```

When the average BPM goes above 75, the vibration motor turns on.

## Current limitations

This is still a prototype. The current version mainly focuses on heart-rate measurement and vibration feedback.

The BPM reading can be affected by:

* Finger movement
* Finger pressure
* Sensor placement
* Ambient light
* Sensor quality

The vibration threshold can also be changed in the code depending on the requirement.

## Future improvements

Some things I plan to add or improve:

* Bluetooth connection to a mobile application
* Better heart-rate filtering
* Vibration frequency based on the user's BPM
* Battery level monitoring
* Data logging
* A proper wearable enclosure
* Better stress detection instead of using only heart rate

## Disclaimer

This project is made for learning and experimentation. It is not intended to be used as a medical device or for medical diagnosis.

## Project Status

The basic prototype is currently working with heart-rate measurement, BPM calculation, finger detection, and vibration motor control.

More features will be added as the project develops.
