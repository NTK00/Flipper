# POCSAG French - Flipper Zero Application

A Flipper Zero application for receiving and displaying POCSAG messages on French frequencies.

## Features

- **Frequency Support**: Receives POCSAG messages on the following French frequencies:
  - 466.025 MHz
  - 466.050 MHz
  - 466.075 MHz
  - 466.175 MHz
  - 466.20625 MHz
  - 466.23125 MHz

- **Frequency Selection**: Choose a specific frequency from the settings menu
- **Hopping Mode**: Automatically scan through all supported frequencies
- **Message History**: View received messages
- **Real-time Display**: See messages as they are received

## Installation

1. **Clone this repository** or download the `pocsag_french` folder
2. **Copy the folder** to your Flipper Zero firmware's `applications_user` directory
3. **Rebuild the firmware** using the Flipper Zero build system
4. **Flash the firmware** to your device

## Usage

### Main Menu
- **Start Receiver**: Begin receiving POCSAG messages
- **History**: View previously received messages
- **Settings**: Configure frequency and hopping mode

### Settings
- **Frequency**: Select which frequency to monitor (when not in hopping mode)
- **Hopping Mode**: Toggle between fixed frequency and frequency hopping
  - **OFF**: Stay on the selected frequency
  - **ON**: Automatically cycle through all supported frequencies

### Receiver Screen
- Shows current frequency
- Displays current mode (Fixed or Hopping)
- If in hopping mode, shows current hop index
- Press **BACK** to return to main menu

## Technical Details

### Protocol
- **Protocol**: POCSAG (Post Office Code Standardisation Advisory Group)
- **Baud Rates**: 512, 1200, 2400 bps
- **Modulation**: 2FSK with 9.5KHz frequency deviation

### Hardware Requirements
- **Radio Module**: CC1101 Sub-GHz module (required for Flipper Zero)
- **Antenna**: Proper antenna for 466 MHz frequencies

## Frequency Configuration

The application comes pre-configured with the standard French POCSAG frequencies. You can modify the frequency list by editing the `pocsag_french_frequencies.c` file.

## Custom Settings

You can create a custom settings file at `/ext/pocsag_french/settings.txt` to add additional frequencies or modify existing ones. The format follows the Flipper Zero sub-GHz settings format.

## Credits

- **Original POCSAG Implementation**: @xMasterX (flipper-pager)
- **Protocol Improvements**: @Shmuma, @htotoo
- **This Application**: @NTK00

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

## Support

For issues or questions, please open an issue on the GitHub repository.
