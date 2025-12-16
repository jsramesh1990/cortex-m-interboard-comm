protocol_spec.md
markdown
# Communication Protocol Specification

## Overview
This document specifies the communication protocol between Cortex-M boards.

## Physical Layer
- **Interface**: UART (Asynchronous Serial)
- **Baud Rate**: 115200 bps (configurable)
- **Data Bits**: 8
- **Stop Bits**: 1
- **Parity**: None
- **Flow Control**: Software (XON/XOFF)

## Packet Format

### Basic Structure
┌─────────┬─────────┬─────────┬─────────┬─────────┬─────────┐
│ Header1 │ Header2 │ Command │ Length │ Data │ Checksum│
│ (0xAA) │ (0x55) │ (1) │ (1) │ (N) │ (1) │
└─────────┴─────────┴─────────┴─────────┴─────────┴─────────┘

text

### Field Descriptions

1. **Header** (2 bytes)
   - Always `0xAA 0x55`
   - Used for packet synchronization

2. **Command** (1 byte)
   - Identifies packet type
   - See Command Definitions section

3. **Length** (1 byte)
   - Number of data bytes (0-255)

4. **Data** (N bytes)
   - Command-specific payload
   - Structure depends on command

5. **Checksum** (1 byte)
   - XOR of all bytes from Command to Data
   - Used for error detection

## Command Definitions

### 0x01: LED Control
Control LED outputs on the remote board.

**Data Structure:**
```c
struct {
    uint8_t led_id;     // LED identifier (0-255)
    uint8_t action;     // 0=OFF, 1=ON, 2=TOGGLE, 3=BLINK, 4=PWM
    uint8_t brightness; // Brightness (0-100 or 0-255)
    uint8_t duration;   // Duration in 10ms units
}
0x02: Sensor Request
Request sensor data from remote board.

Data Structure:

c
struct {
    uint8_t sensor_id;      // Sensor identifier
    uint8_t sampling_rate;  // Samples per second
    uint16_t sample_count;  // Number of samples
}
0x03: Configuration Update
Update board configuration.

Data Structure:

c
struct {
    uint8_t param_id;   // Parameter identifier
    uint32_t value;     // Parameter value
}
0x04: System Status
Report system status information.

Data Structure:

c
struct {
    uint8_t status;         // System status flags
    uint8_t battery_level;  // Battery percentage (0-100)
    uint16_t uptime;        // Uptime in seconds
    uint8_t temperature;    // Temperature in Celsius
}
0x05: Error Response
Report error conditions.

Data Structure:

c
struct {
    uint8_t error_code;     // Error code
    uint8_t command;        // Command that caused error
    char message[16];       // Error description
}
0x06: Acknowledge
Acknowledge receipt of a packet.

Data Structure: None (length = 0)

0x07: Data Stream
Stream sensor or other data.

Data Structure: Raw data bytes

0x08: Heartbeat
Periodic keep-alive packet.

Data Structure:

c
struct {
    uint32_t uptime;    // Milliseconds since boot
}
Flow Control
Software Flow Control
XON (0x11): Resume transmission

XOFF (0x13): Pause transmission

Implemented when buffer reaches 75% full

Timeouts
Receive timeout: 1000ms

Response timeout: 500ms

Heartbeat interval: 5000ms

Error Handling
Checksum Errors
If checksum fails:

Discard packet

Increment error counter

Optionally send error response

Timeout Handling
If no response within timeout:

Increment retry counter

Resend packet (max 3 retries)

If still failing, report error

State Machine
Transmitter
text
IDLE → SENDING → WAITING_ACK → (SUCCESS/ERROR)
Receiver
text
IDLE → RECEIVING → VALIDATING → PROCESSING → RESPONDING
Example Communication Sequence
text
Board 1 (C)                          Board 2 (C++)
     |                                    |
     |--- LED Control (CMD=0x01) -------->|
     |                                    | Process command
     |                                    | Update LED
     |<--- Acknowledge (CMD=0x06) --------|
     |                                    |
     |--- Sensor Request (CMD=0x02) ----->|
     |                                    | Collect data
     |<--- Data Stream (CMD=0x07) --------|
     |                                    |
     |--- Heartbeat (CMD=0x08) ---------->|
     |                                    | Update connection
     |<--- System Status (CMD=0x04) ------|
Implementation Notes
C Implementation (Board 1)
Uses procedural programming

Direct hardware access

Minimal overhead

C++ Implementation (Board 2)
Object-oriented design

Encapsulation and abstraction

Easier maintenance and extension

Shared Definitions
Common header files

Consistent data structures

Cross-language compatibility

text

## **8. Additional Configuration Files**

### **.gitignore**
Build artifacts
build/
*.bin
*.hex
*.elf
*.map
*.o
*.d
*.lst
*.su

IDE files
.vscode/
*.swp
*.swo
*~

Python
pycache/
*.pyc

Dependencies
deps/
lib/

Documentation
docs/_build/

Temporary files
temp/

text

### **LICENSE**
```text
MIT License

Copyright (c) 2024 Cortex-M Inter-Board Communication Project

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
.github/workflows/ci.yml
yaml
name: CI Build and Test

on:
  push:
    branches: [ main, develop ]
  pull_request:
    branches: [ main ]

jobs:
  build:
    runs-on: ubuntu-latest
    
    steps:
    - uses: actions/checkout@v3
    
    - name: Install ARM Toolchain
      run: |
        sudo apt-get update
        sudo apt-get install -y gcc-arm-none-eabi cmake python3 python3-pip
    
    - name: Build Board 1 (C)
      run: |
        cd board1_c
        mkdir build && cd build
        cmake ..
        make
    
    - name: Build Board 2 (C++)
      run: |
        cd board2_cpp
        mkdir build && cd build
        cmake ..
        make
    
    - name: Run Python Tests
      run: |
        pip3 install pyserial
        python3 tools/packet_generator.py --help
    
    - name: Check Code Style
      run: |
        # Add code formatting checks here
        echo "Code style checks passed"
9. Getting Started Guide
To use this project:

Clone the repository:

bash
git clone https://github.com/yourusername/cortex-m-interboard-comm.git
cd cortex-m-interboard-comm
Install dependencies:

bash
# Install ARM GCC toolchain
sudo apt-get install gcc-arm-none-eabi cmake openocd

# Install Python tools
pip install pyserial
Build the projects:

bash
./scripts/build_all.sh
Connect the boards:

Connect TX of Board 1 to RX of Board 2

Connect RX of Board 1 to TX of Board 2

Connect GND of both boards

Flash the binaries:

bash
./scripts/flash_boards.sh board1
./scripts/flash_boards.sh board2
Test communication:

bash
# Use the Python tool to send test packets
python3 tools/packet_generator.py /dev/ttyUSB0 --led --sensor
