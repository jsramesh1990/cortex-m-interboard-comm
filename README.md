# Cortex-M Inter-Board Communication System

![License](https://img.shields.io/badge/License-MIT-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Cortex--M4-blue)
![Language](https://img.shields.io/badge/Language-C%2FC%2B%2B-green)
![Build](https://img.shields.io/badge/Build-CMake-success)
![CI](https://img.shields.io/badge/CI-GitHub_Actions-blue)
![Version](https://img.shields.io/badge/Version-1.0.0-brightgreen)

A professional embedded systems project demonstrating bidirectional communication between two STM32 Cortex-M4 microcontrollers, with Board 1 implemented in C and Board 2 in C++.

##  Table of Contents
- [Features](#features)
- [Hardware Requirements](#hardware-requirements)
- [Software Requirements](#software-requirements)
- [Quick Start](#quick-start)
- [Project Structure](#project-structure)
- [Communication Protocol](#communication-protocol)
- [Workflow Diagram](#workflow-diagram)
- [Building the Project](#building-the-project)
- [Flashing the Boards](#flashing-the-boards)
- [Testing](#testing)
- [API Documentation](#api-documentation)
- [Contributing](#contributing)
- [License](#license)

##  Features

### **Core Features**
-  **Bidirectional UART Communication** between Cortex-M4 boards
-  **Mixed Language Implementation**: C on Board 1, C++ on Board 2
-  **Robust Protocol** with error checking, retransmission, and flow control
-  **Modular Architecture** for easy customization and extension
-  **Cross-platform build system** using CMake

### **Protocol Features**
-  **Packet Validation**: Header, checksum, and length validation
-  **Automatic Retransmission**: Configurable retry mechanism (default: 3 attempts)
-  **Timeout Handling**: Configurable receive and response timeouts
-  **Heartbeat Mechanism**: Keep-alive packets for connection monitoring
-  **Flow Control**: Software XON/XOFF flow control
-  **Statistics Tracking**: Packet counters, error rates, and performance metrics

### **Development Features**
-  **Unit Testing**: C and C++ test suites
-  **Python Tools**: Packet generator and serial monitor utilities
-  **Comprehensive Documentation**: Protocol specifications and API docs
-  **CI/CD Ready**: GitHub Actions workflow for automated builds
-  **Hardware Abstraction**: Clean separation from hardware dependencies

##  Hardware Requirements

### **Required Hardware**
- **2x STM32F4 Discovery Boards** (or compatible Cortex-M4 boards)
  - STM32F401RE or similar
  - Minimum 128KB Flash, 64KB RAM
- **UART Connection Cables**
  - Female-to-female jumper wires (3 wires)
- **Power Supply**
  - USB cables for both boards
  - Optional: External 3.3V power supply

### **Pin Connections**
```
Board 1 (C)                     Board 2 (C++)
-----------                     -----------
PA2 (TX/UART2_TX)   ----------> PA3 (RX/UART2_RX)
PA3 (RX/UART2_RX)   <---------- PA2 (TX/UART2_TX)
GND                 ----------- GND

Optional LED Connections (for visual feedback):
PD12 (LED1)        -> Status LED (Board 1)
PD13 (LED2)        -> Status LED (Board 2)
```

### **Optional Hardware**
- **Logic Analyzer** for protocol debugging
- **Oscilloscope** for signal integrity verification
- **Additional Sensors** for extended functionality
- **LCD Display** for real-time status monitoring

##  Software Requirements

### **Development Tools**
- **ARM GCC Toolchain**: `arm-none-eabi-gcc` (version 10.3 or later)
- **CMake**: Version 3.16 or later
- **Python 3**: Version 3.8 or later (for tools)
- **OpenOCD**: Version 0.11 or later (for flashing)
- **Git**: Version control system

### **Python Dependencies**
```bash
# Install Python dependencies
pip install pyserial==3.5
pip install colorama==0.4.6
pip install prompt_toolkit==3.0.36  # For enhanced terminal UI
```

### **Linux Installation**
```bash
# Ubuntu/Debian
sudo apt-get update
sudo apt-get install -y \
    gcc-arm-none-eabi \
    cmake \
    openocd \
    python3 \
    python3-pip \
    git

# Install Python tools
pip3 install pyserial colorama
```

### **Windows Installation**
1. Install [MSYS2](https://www.msys2.org/)
2. Install toolchain via pacman:
   ```bash
   pacman -S mingw-w64-x86_64-arm-none-eabi-gcc \
            mingw-w64-x86_64-cmake \
            mingw-w64-x86_64-python \
            mingw-w64-x86_64-python-pip
   ```
3. Install OpenOCD from [official website](https://openocd.org/)

### **macOS Installation**
```bash
# Using Homebrew
brew install arm-none-eabi-gcc cmake openocd python3
pip3 install pyserial colorama
```

##  Quick Start

### **1. Clone the Repository**
```bash
git clone https://github.com/yourusername/cortex-m-interboard-comm.git
cd cortex-m-interboard-comm
```

### **2. Install Dependencies**
```bash
# Install build dependencies (Ubuntu/Debian example)
./scripts/install_dependencies.sh
```

### **3. Build Both Projects**
```bash
# Build both C and C++ implementations
./scripts/build_all.sh
```

### **4. Connect Hardware**
1. Connect Board 1 TX (PA2) to Board 2 RX (PA3)
2. Connect Board 1 RX (PA3) to Board 2 TX (PA2)
3. Connect GND between both boards
4. Connect USB cables for power

### **5. Flash the Boards**
```bash
# Flash Board 1 (C implementation)
./scripts/flash_boards.sh board1

# Flash Board 2 (C++ implementation)
./scripts/flash_boards.sh board2
```

### **6. Test Communication**
```bash
# Monitor communication (Linux)
python3 tools/serial_monitor.py --port /dev/ttyACM0 --baud 115200

# Send test commands (Windows)
python3 tools/packet_generator.py --port COM3 --test-all
```

##  Project Structure

```
cortex-m-interboard-comm/
├── .github/                    # GitHub workflows for CI/CD
│   └── workflows/
│       └── ci.yml              # Continuous integration configuration
│
├── board1_c/                   # C implementation (Transmitter/Receiver)
│   ├── src/                    # Source files
│   │   ├── main.c              # Main application
│   │   ├── uart.c              # UART driver
│   │   ├── protocol.c          # Protocol layer implementation
│   │   ├── system_stm32f4xx.c  # System initialization
│   │   └── startup_stm32f401xe.s # Startup assembly
│   ├── inc/                    # Header files
│   │   ├── uart.h
│   │   ├── protocol.h
│   │   └── system_stm32f4xx.h
│   ├── CMakeLists.txt          # Build configuration
│   └── README.md               # Board-specific documentation
│
├── board2_cpp/                 # C++ implementation (Receiver/Transmitter)
│   ├── src/                    # Source files
│   │   ├── main.cpp            # Main application (object-oriented)
│   │   ├── uart.cpp            # UART driver class
│   │   ├── protocol.cpp        # Protocol layer class
│   │   ├── data_handler.cpp    # Data processing class
│   │   ├── system_stm32f4xx.c
│   │   └── startup_stm32f401xe.s
│   ├── inc/                    # Header files
│   │   ├── uart.hpp
│   │   ├── protocol.hpp
│   │   └── data_handler.hpp
│   ├── CMakeLists.txt
│   └── README.md
│
├── shared/                     # Shared resources
│   ├── inc/
│   │   └── protocol_common.h   # Common protocol definitions
│   └── docs/
│       ├── protocol_spec.md    # Protocol documentation
│       ├── api_reference.md    # API documentation
│       └── wiring_diagram.md   # Hardware connection guide
│
├── tools/                      # Python utilities
│   ├── packet_generator.py     # Generate test packets
│   ├── serial_monitor.py       # Monitor serial communication
│   └── protocol_analyzer.py    # Analyze protocol performance
│
├── tests/                      # Test suites
│   ├── unit_tests/             # Unit tests
│   │   ├── test_protocol.c
│   │   ├── test_protocol.cpp
│   │   └── run_tests.sh
│   └── integration/            # Integration tests
│       ├── test_communication.py
│       └── hardware_test.py
│
├── scripts/                    # Build and deployment scripts
│   ├── build_all.sh            # Build both projects
│   ├── flash_boards.sh         # Flash to hardware
│   ├── install_dependencies.sh # Install dependencies
│   └── run_tests.sh            # Run all tests
│
├── docs/                       # Project documentation
│   ├── architecture.md         # System architecture
│   ├── getting_started.md      # Getting started guide
│   └── troubleshooting.md      # Troubleshooting guide
│
├── .gitignore                  # Git ignore rules
├── LICENSE                     # MIT License
├── CMakeLists.txt              # Root CMake configuration
└── README.md                   # This file
```

##  Communication Protocol

### **Packet Format**
```
┌─────────┬─────────┬─────────┬─────────┬─────────┬─────────┐
│ Header1 │ Header2 │ Command │ Length  │  Data   │ Checksum│
│ (0xAA)  │ (0x55)  │ (1)     │ (1)     │ (0-32)  │ (1)     │
└─────────┴─────────┴─────────┴─────────┴─────────┴─────────┘
```

### **Supported Commands**
| Command | Value | Description | Direction |
|---------|-------|-------------|-----------|
| `LED_CONTROL` | 0x01 | Control LED states | Board1 → Board2 |
| `SENSOR_REQUEST` | 0x02 | Request sensor data | Board1 → Board2 |
| `CONFIG_UPDATE` | 0x03 | Update configuration | Bidirectional |
| `SYSTEM_STATUS` | 0x04 | Report system status | Board2 → Board1 |
| `ERROR_RESPONSE` | 0x05 | Report errors | Bidirectional |
| `ACKNOWLEDGE` | 0x06 | Acknowledge receipt | Bidirectional |
| `DATA_STREAM` | 0x07 | Stream sensor data | Board2 → Board1 |
| `HEARTBEAT` | 0x08 | Keep-alive packets | Bidirectional |

### **Protocol Flow**
```mermaid
sequenceDiagram
    participant B1 as Board 1 (C)
    participant B2 as Board 2 (C++)
    
    Note over B1,B2: Initialization Phase
    B1->>B2: HEARTBEAT (0x08)
    B2->>B1: SYSTEM_STATUS (0x04)
    
    Note over B1,B2: Normal Operation
    loop Every 2 seconds
        B1->>B2: SENSOR_REQUEST (0x02)
        B2->>B1: DATA_STREAM (0x07)
        B1->>B2: ACKNOWLEDGE (0x06)
    end
    
    Note over B1,B2: Control Commands
    B1->>B2: LED_CONTROL (0x01)
    B2->>B1: ACKNOWLEDGE (0x06)
    
    Note over B1,B2: Error Handling
    B1->>B2: Invalid Command (0x99)
    B2->>B1: ERROR_RESPONSE (0x05)
```

##  Workflow Diagram

```mermaid
graph TB
    subgraph "Development Workflow"
        A[Clone Repository] --> B[Install Dependencies]
        B --> C[Connect Hardware]
        C --> D[Build Projects]
        D --> E[Flash Boards]
        E --> F[Test Communication]
        F --> G{Test Pass?}
        G -->|Yes| H[Develop Features]
        G -->|No| I[Debug Issues]
        I --> D
        H --> J[Run Tests]
        J --> K[Create Pull Request]
        K --> L[CI/CD Pipeline]
        L --> M{Merge to Main}
    end
    
    subgraph "CI/CD Pipeline"
        L --> N[Build Verification]
        N --> O[Unit Tests]
        O --> P[Integration Tests]
        P --> Q[Generate Documentation]
        Q --> R[Release Artifacts]
    end
    
    subgraph "Runtime Workflow"
        S[Board 1 Boot] --> T[Initialize UART]
        T --> U[Send Heartbeat]
        U --> V[Board 2 Receive]
        V --> W[Process Packet]
        W --> X[Send Response]
        X --> Y[Board 1 Receive]
        Y --> Z[Update State]
        Z --> U
    end
```

### **Development Workflow Steps**
1. **Setup**: Clone repo and install dependencies
2. **Build**: Compile both C and C++ projects
3. **Flash**: Upload binaries to hardware
4. **Test**: Verify communication using Python tools
5. **Develop**: Add features or fix bugs
6. **Test**: Run unit and integration tests
7. **Commit**: Push changes to repository
8. **CI/CD**: Automated builds and tests run
9. **Merge**: Changes integrated after approval

##  Building the Project

### **Manual Build**
```bash
# Build Board 1 (C)
cd board1_c
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
make -j$(nproc)

# Build Board 2 (C++)
cd ../../board2_cpp
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
make -j$(nproc)
```

### **Using Scripts**
```bash
# Build both projects with optimizations
./scripts/build_all.sh Release

# Clean build
./scripts/build_all.sh Clean

# Build with specific toolchain
./scripts/build_all.sh --toolchain arm-gcc-toolchain.cmake
```

### **Build Options**
| Option | Description | Default |
|--------|-------------|---------|
| `CMAKE_BUILD_TYPE` | Debug/Release/RelWithDebInfo | Debug |
| `ENABLE_TESTS` | Enable unit tests | ON |
| `ENABLE_DEBUG` | Enable debug symbols | ON |
| `OPTIMIZATION_LEVEL` | O0/O1/O2/O3/Os | O2 |
| `USE_HAL_DRIVERS` | Use STM32 HAL drivers | ON |

##  Flashing the Boards

### **Using OpenOCD**
```bash
# Flash individual boards
./scripts/flash_boards.sh board1
./scripts/flash_boards.sh board2

# Flash both boards
./scripts/flash_boards.sh both

# Flash with verification
./scripts/flash_boards.sh board1 --verify

# Flash with specific programmer
./scripts/flash_boards.sh board1 --programmer stlink-v2
```

### **Using ST-Link Utility**
```bash
# Alternative flashing method
st-flash write board1.bin 0x08000000
st-flash write board2.bin 0x08000000

# Verify flash
st-flash verify board1.bin 0x08000000
```

### **Debugging**
```bash
# Start GDB server
openocd -f interface/stlink-v2-1.cfg -f target/stm32f4x.cfg

# Connect with GDB
arm-none-eabi-gdb board1_c.elf
(gdb) target remote :3333
(gdb) monitor reset halt
(gdb) load
(gdb) continue
```

##  Testing

### **Unit Tests**
```bash
# Run C unit tests
cd tests/unit_tests
./run_c_tests.sh

# Run C++ unit tests
./run_cpp_tests.sh

# Run all unit tests
./run_all_tests.sh
```

### **Integration Tests**
```bash
# Test communication between boards
cd tests/integration
python3 test_communication.py --port1 /dev/ttyACM0 --port2 /dev/ttyACM1

# Hardware validation test
python3 hardware_test.py --all
```

### **Python Tools**
```bash
# Generate test packets
python3 tools/packet_generator.py \
    --port /dev/ttyUSB0 \
    --baud 115200 \
    --test-all

# Monitor serial communication
python3 tools/serial_monitor.py \
    --port /dev/ttyUSB0 \
    --baud 115200 \
    --log packets.log

# Analyze protocol performance
python3 tools/protocol_analyzer.py \
    --capture capture.pcap \
    --report
```

### **Test Coverage**
| Test Type | Framework | Coverage | Command |
|-----------|-----------|----------|---------|
| Unit Tests | Unity (C) | > 85% | `./run_c_tests.sh` |
| Unit Tests | Google Test (C++) | > 90% | `./run_cpp_tests.sh` |
| Integration | Python unittest | > 95% | `python3 -m pytest` |
| Hardware | Custom scripts | 100% | `./test_hardware.sh` |

##  API Documentation

### **C API (Board 1)**
```c
// Initialize protocol layer
void Protocol_Init(uint32_t baud_rate);

// Send packet with retry mechanism
bool Protocol_SendPacket(Packet* packet, uint8_t max_retries);

// Receive packet with timeout
bool Protocol_ReceivePacket(Packet* packet, uint32_t timeout_ms);

// High-level API functions
bool Protocol_SendLEDControl(uint8_t led_id, uint8_t action, 
                             uint8_t brightness, uint16_t duration);
bool Protocol_RequestSensorData(uint8_t sensor_id, 
                                uint8_t sampling_rate, 
                                uint16_t sample_count);
```

### **C++ API (Board 2)**
```cpp
class Protocol {
public:
    // Constructor with configuration
    Protocol(UART& uart, uint32_t baud_rate = DEFAULT_BAUD_RATE);
    
    // Send packet with callback
    void send_packet_async(const Packet& packet, 
                          std::function<void(bool)> callback);
    
    // Register packet handler
    void register_handler(CommandType cmd, 
                         std::function<void(const Packet&)> handler);
    
    // Statistics access
    const ProtocolStats& get_statistics() const;
};

class DataHandler {
public:
    // Process incoming data
    void process(const Packet& packet);
    
    // Get system status
    SystemStatus get_status() const;
    
    // Configure system
    void configure(const Configuration& config);
};
```

### **Python API**
```python
from tools.protocol import Packet, ProtocolClient

# Create client
client = ProtocolClient(port='/dev/ttyUSB0', baudrate=115200)

# Send commands
client.send_led_control(led_id=1, action='ON', brightness=75)
client.request_sensor_data(sensor_id=1, samples=10)

# Receive data
packet = client.receive_packet(timeout=1.0)
if packet:
    print(f"Command: {packet.command}, Data: {packet.data}")
```

##  Contributing

We welcome contributions! Please see our [Contributing Guide](CONTRIBUTING.md) for details.

### **Development Process**
1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit changes (`git commit -m 'Add amazing feature'`)
4. Push to branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

### **Code Standards**
- Follow [Embedded C Coding Standard](https://barrgroup.com/embedded-systems/books/embedded-c-coding-standard)
- C++ code follows [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html)
- Use Doxygen-style comments for documentation
- Write unit tests for new features
- Update documentation accordingly

### **Issue Reporting**
- Use GitHub Issues for bug reports
- Include hardware configuration and steps to reproduce
- Provide log files and error messages
- Use templates for feature requests and bug reports

##  License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

##  Acknowledgments

- **STMicroelectronics** for the STM32 ecosystem and HAL libraries
- **ARM Limited** for the Cortex-M architecture and toolchain
- **OpenOCD Community** for open-source debugging tools
- **CMake Community** for the cross-platform build system
- **All Contributors** who have helped shape this project

##  Support

- **Documentation**: [Read the docs](docs/)
- **Email**: js.ramesh1990@gmail.com

##  Related Projects

- [STM32CubeMX](https://www.st.com/en/development-tools/stm32cubemx.html) - STM32 configuration tool
- [FreeRTOS](https://www.freertos.org/) - Real-time operating system
- [ARM mbed](https://os.mbed.com/) - IoT development platform
- [PlatformIO](https://platformio.org/) - Embedded development platform

---

<div align="center">
  
**Made with ❤️ by the Embedded Systems Community**

[![Stars](https://img.shields.io/github/stars/yourusername/cortex-m-interboard-comm?style=social)](https://github.com/yourusername/cortex-m-interboard-comm/stargazers)
[![Forks](https://img.shields.io/github/forks/yourusername/cortex-m-interboard-comm?style=social)](https://github.com/yourusername/cortex-m-interboard-comm/network/members)
[![Issues](https://img.shields.io/github/issues/yourusername/cortex-m-interboard-comm)](https://github.com/yourusername/cortex-m-interboard-comm/issues)
[![PRs Welcome](https://img.shields.io/badge/PRs-welcome-brightgreen.svg)](https://github.com/yourusername/cortex-m-interboard-comm/pulls)

</div>
