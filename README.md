# Traffic Manager

An embedded systems science project built for exhibition, implemented in C. It controls traffic lights and servo motors on an Arduino UNO R3 to simulate an automated traffic-management intersection.

## Table of Contents

- [Traffic Manager](#traffic-manager)
  - [Table of Contents](#table-of-contents)
  - [Contributors](#contributors)
  - [Prerequisites](#prerequisites)
    - [Software](#software)
    - [Hardware](#hardware)
  - [Setup Instructions (Windows + WSL)](#setup-instructions-windows--wsl)
    - [Step 1 — Install WSL and the build tools](#step-1--install-wsl-and-the-build-tools)
    - [Step 2 — Share the Arduino USB device with WSL](#step-2--share-the-arduino-usb-device-with-wsl)
    - [Step 3 — Connect and verify the board](#step-3--connect-and-verify-the-board)
    - [Step 4 — Compile and flash](#step-4--compile-and-flash)
  - [Alternative Setup (Linux / macOS)](#alternative-setup-linux--macos)
  - [Wiring Reference](#wiring-reference)
    - [Traffic Lights — Digital Pins](#traffic-lights--digital-pins)
    - [Servo Motors — Analog Pins](#servo-motors--analog-pins)
  - [Usage](#usage)
  - [Troubleshooting](#troubleshooting)
  - [Contributing](#contributing)
  - [License](#license)

## Contributors

| Role | Name | GitHub |
| --- | --- | --- |
| Software Engineering | Sayan Malik | [@msayan19](https://github.com/msayan19) |
| Electrical Engineering | Aushman Karmakar | - |

## Prerequisites

### Software

- **Editor**: [Visual Studio Code](https://code.visualstudio.com/)
- **Compiler**: `avr-gcc` (version 14.3.0)
- **Toolchain / utilities**: `avrdude`, `binutils-avr`, `avr-libc`, `make`
- **Windows users**: [WSL 2](https://learn.microsoft.com/en-us/windows/wsl/) with Ubuntu, plus [usbipd-win](https://github.com/dorssel/usbipd-win) for USB passthrough

### Hardware

| Item | Quantity | Notes |
| --- | --- | --- |
| Arduino UNO R3 (ATmega328P) | 1 | Main microcontroller |
| Jumper wires | As needed | |
| Red LEDs | 3 | Traffic lights |
| Yellow LEDs | 3 | Traffic lights |
| Green LEDs | 3 | Traffic lights |
| 220 Ω resistors | 12 | One per LED |
| Servo motors | 4 | |
| 9V batteries | 2 | For servo / external power |
| 9V battery connectors | 2 | |
| UNO power supply | 1 | |

---

## Setup Instructions (Windows + WSL)

### Step 1 — Install WSL and the build tools

Open **PowerShell as Administrator** (make sure you have an active internet connection and sufficient storage and RAM), then run:

> [!NOTE]
> This installs **Ubuntu** by default, which is recommended.

```powershell
# 1. Install WSL (installs Ubuntu by default)
wsl --install
```

Restart if prompted, launch Ubuntu, and finish the initial setup (username, password). Then install the toolchain inside Ubuntu:

```bash
# 2. Install the required build tools
sudo apt install gcc-avr avr-libc binutils-avr avrdude make

# 3. Verify the installation
make --version
avr-gcc --version
avrdude -v
```

### Step 2 — Share the Arduino USB device with WSL

Arduino boards connect via USB, and WSL cannot access Windows USB devices by default. We use **usbipd-win** to pass the device through.

In **PowerShell (Administrator)**:

```powershell
# 1. Install usbipd-win
winget install usbipd.usbipd-win

# 2. Verify the installation
usbipd --version

# 3. List USB devices and find the BUSID of your Arduino (e.g. 3-1)
usbipd list

# 4. Bind the device (replace 3-1 with your BUSID; run once per device)
usbipd bind --busid 3-1

# 5. Attach the device to WSL
usbipd attach --wsl --busid 3-1
```

> [!IMPORTANT]
> Use the **same BUSID** in both the `bind` and `attach` commands. The device must be attached every time you replug the board or reboot (unless auto-attach is configured).

### Step 3 — Connect and verify the board

1. Connect the Arduino UNO to your PC via USB.
2. Inside WSL, verify the device is visible:

    ```bash
    ls /dev/ttyUSB*
    # Expected output: something like /dev/ttyUSB0
    ```

3. Note the device path. If it is not `/dev/ttyUSB0`, update `AVRDUDE_PORT` (or the equivalent variable) in the `Makefile`.

### Step 4 — Compile and flash

Inside the project directory (WSL):

```bash
# Build the firmware
make

# Flash it to the Arduino UNO
make flash
```

The board resets and starts running the program immediately after flashing.

---

## Alternative Setup (Linux / macOS)

On native Linux (and most Unix-like systems), skip the WSL/usbipd steps entirely:

```bash
# Debian / Ubuntu
sudo apt install gcc-avr avr-libc binutils-avr avrdude make
```

```bash
# macOS
brew install avr-gcc avrdude make
```

Connect the board, verify the serial port (`ls /dev/ttyUSB*` on Linux, `ls /dev/cu.usb*` on macOS), adjust the `Makefile` if needed, then run `make` and `make flash`.

## Wiring Reference

### Traffic Lights — Digital Pins

**Codename:** `LI` — uses digital pins.

| Signal | Red | Yellow | Green |
| ------ | --- | ------ | ----- |
| LI1 | D2 | D3 | D4 |
| LI2 | D5 | D6 | D7 |
| LI3 | D8 | D9 | D10 |
| LI4 | D11 | D12 | D13 |

> [!TIP]
> Always place a 220 Ω resistor in series with each LED. On the UNO, the analog pins A0–A5 can also be used as digital I/O, which is why the servos are connected there.

### Servo Motors — Analog Pins

**Codename:** `SM` — uses analog pins (A0–A3 function as digital I/O).

| Motor | Pin |
| ----- | --- |
| SM1 | A0 |
| SM2 | A1 |
| SM3 | A2 |
| SM4 | A3 |

## Usage

Once flashed, the Traffic Manager runs autonomously: it cycles the traffic lights through their sequence and drives the four servos to simulate barrier/gate movement at the intersection. No further input is required; reset the board to restart the program.

## Troubleshooting

| Problem | Possible fix |
| --- | --- |
| `/dev/ttyUSB*` not found | Re-run `usbipd attach --wsl --busid <BUSID>`; confirm the board appears in `usbipd list` |
| Permission denied on serial port | Run `sudo usermod -aG dialout $USER`, then log out and back in (Linux/WSL) |
| Upload errors / device busy | Close any serial monitor using the port and retry `make flash` |
| Servos jitter or brown-out | Power servos from the external 9V supply, not the Arduino 5V rail |

## Contributing

Found a bug or want to improve something?

1. Open an [issue](../../issues) describing the problem.
2. Fork the repository and create a feature branch.
3. Submit a pull request with your fix — please make sure it works and is tested before submitting.

## License

This project is released under the [MIT License](LICENSE) — see the file for details.
