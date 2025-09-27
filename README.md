# Monitor Light Bar ARGB Controller

Arduino project for controlling WS2812B/NeoPixel LED strips with customizable colors and brightness levels using two push buttons.

## Features

- 🎨 **5 Warm Color Presets**: Cycle through Peach Puff, Peach, Sandy Brown, Amber and Cool White colors
- 🔆 **5 Brightness Levels**: 0%, 25%, 50%, 75%, and 100% brightness control
- 🔘 **Simple Button Interface**: Two buttons for color and brightness control
- 🚀 **Debounced Input**: Reliable button press detection with software debouncing
- 🔧 **Configurable**: Easy to modify LED count and pin assignments

## Hardware Requirements

### Components
- ESP8266 development board (NodeMCU, Wemos D1 Mini, etc.)
- WS2812B/NeoPixel LED strip (up to 32 LEDs by default)
- 2x Push buttons (normally open)
- 2x 10kΩ resistors (if not using internal pull-ups)
- Breadboard and jumper wires
- External power supply (recommended for >10 LEDs)

### Pin Configuration

| Component | ESP8266 Pin | GPIO | Description |
|-----------|-------------|------|-------------|
| LED Strip Data | D4 | GPIO2 | Data signal to LED strip |
| Color Button | D3 | GPIO0 | Cycles through colors |
| Brightness Button | D2 | GPIO4 | Adjusts brightness |

## Wiring Diagram

![Wiring Diagram](wiring_diagram.png "Wiring Diagram!")

### Basic Connections
1. **LED Strip**:
   - Data pin → D4 (GPIO2)
   - VCC → 5V (or external power supply)
   - GND → GND

2. **Buttons**:
   - Color Button: One side to D3, other side to GND
   - Brightness Button: One side to D2, other side to GND
   - Uses internal pull-up resistors

## Software Requirements

### Libraries
- **Adafruit NeoPixel**: Install via Arduino IDE Library Manager

### Installation Steps
1. Open Arduino IDE
2. Go to **Sketch** → **Include Library** → **Manage Libraries**
3. Search for "Adafruit NeoPixel"
4. Install the latest version

## Configuration

### LED Count
Modify the `LED_COUNT` constant to match your LED strip:
```cpp
#define LED_COUNT      32    // Change this to your actual number of LEDs
```

### Custom Colors
Edit the `colors[]` array to use different colors:
```cpp
uint32_t colors[] = {
  0xFFB46B,  // Peach Puff
  0xFFC58F,  // Peach
  0xFFFD6AA, // Sandy Brown
  0xFFE4C4,  // Amber
  0xFFFFFF   // Cool White 
};
```

### Brightness Levels
Adjust the `brightnessLevels[]` array for different brightness steps:
```cpp
uint8_t brightnessLevels[] = {0, 64, 128, 191, 255}; // 0%, 25%, 50%, 75%, 100%
```

## Usage

1. **Power on** the ESP8266
2. **Color Control**: Press the color button (D3) to cycle through the 4 warm colors
3. **Brightness Control**: Press the brightness button (D2) to cycle through 5 brightness levels
4. **Serial Monitor**: Open at 115200 baud for debugging information

## Code Structure

### Main Functions
- `setup()`: Initializes hardware and default settings
- `loop()`: Main execution loop handling button presses
- `handleColorButton()`: Processes color change button with debouncing
- `handleBrightnessButton()`: Processes brightness change button with debouncing
- `setStripColor()`: Updates all LEDs with the selected color

### Key Features
- **Software Debouncing**: 50ms debounce delay prevents multiple triggers
- **Circular Arrays**: Colors and brightness levels cycle automatically
- **Immediate Response**: LED updates happen instantly after button press

## Power Considerations

- **Small strips** (1-10 LEDs): Can be powered directly from ESP8266
- **Larger strips** (10+ LEDs): Recommend external 5V power supply
- **Maximum current**: Each LED draws ~60mA at full white brightness
- **Power calculation**: Total LEDs × 60mA × 3 (RGB) = Total current needed

## Troubleshooting

### LEDs Not Lighting
- Check wiring connections
- Verify LED strip type (WS2812B/NeoPixel)
- Ensure adequate power supply
- Check LED_COUNT matches your strip

### Buttons Not Responding
- Verify button wiring (one side to pin, other to GND)
- Check if internal pull-ups are enabled
- Try increasing debounce delay

### Flickering or Unstable Colors
- Add capacitor (100-1000µF) across power supply
- Use shorter wires between ESP8266 and LED strip
- Ensure stable power supply