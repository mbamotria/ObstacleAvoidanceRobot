# Ultrasonic Obstacle Avoiding Robot

This is a PlatformIO project for an ESP32-based obstacle avoiding robot using an ultrasonic sensor (HC-SR04). The robot uses L298N motor driver to control two DC motors.

## Features

- **High-Accuracy Distance Measurement**: Uses median filtering with 15 samples to reduce noise.
- **Noise Filtering**: Ignores readings below 26 cm to avoid false positives from sensor noise.
- **Obstacle Avoidance**: Detects obstacles within 45 cm and performs avoidance maneuvers (back up, turn right).
- **Motor Control**: Controls two DC motors for forward movement, backward, turning, and stopping.

## Hardware Requirements

- ESP32 development board
- HC-SR04 ultrasonic sensor
- L298N motor driver module
- Two DC motors
- Power supply (appropriate for motors)
- Connecting wires

## Pin Connections

### Ultrasonic Sensor
- Trig: GPIO 4
- Echo: GPIO 5

### Motor Driver (L298N)
- IN1: GPIO 27 (Right motor IN1)
- IN2: GPIO 26 (Right motor IN2)
- IN3: GPIO 25 (Left motor IN3)
- IN4: GPIO 33 (Left motor IN4)
- ENA: GPIO 14 (Right motor enable)
- ENB: GPIO 32 (Left motor enable)

## Circuit Diagram
![Circuit Diagram](images/circuit_image.png)

## Software Setup

1. Install [PlatformIO](https://platformio.org/) in VS Code.
2. Clone or download this repository.
3. Open the project in VS Code with PlatformIO extension.
4. Build and upload the code to your ESP32 board.

### Building and Uploading

- **Build**: `pio run`
- **Upload**: `pio run --target upload`
- **Monitor**: `pio device monitor` (115200 baud)

## Configuration

You can adjust the following parameters in `src/main.cpp`:

- `OBSTACLE_DISTANCE`: Distance threshold for obstacle detection (default: 45 cm)
- `MOTOR_SPEED`: Motor PWM speed (0-255, default: 100)
- `TURN_DURATION`: Time for turning maneuver (default: 500 ms)
- `POST_TURN_DELAY`: Delay after turning (default: 800 ms)
- `NUM_SAMPLES`: Number of samples for median filtering (default: 15)
- `MIN_VALID_DISTANCE`: Minimum valid distance to consider (default: 26 cm)

## How It Works

1. The ultrasonic sensor continuously measures distance.
2. If an obstacle is detected within the threshold, the robot stops, moves backward briefly, turns right, and continues.
3. Otherwise, it moves forward.
4. Serial output provides distance readings and status messages.

## License

This project is open-source. Feel free to modify and distribute.

## Contributing

Pull requests are welcome. For major changes, please open an issue first to discuss what you would like to change.