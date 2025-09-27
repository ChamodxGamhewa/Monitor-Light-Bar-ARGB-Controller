#include <Adafruit_NeoPixel.h>

// Pin definitions
#define LED_PIN        D4    // GPIO2 - LED strip data pin
#define COLOR_BUTTON   D3    // GPIO0 - Color change button
#define BRIGHT_BUTTON  D2    // GPIO4 - Brightness change button
#define LED_COUNT      32    // Change this to your actual number of LEDs

// Create NeoPixel object
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

// Color array - your specified colors
uint32_t colors[] = {
  0xFFB46B,  // Peach Puff
  0xFFC58F,  // Peach
  0xFFFD6AA, // Sandy Brown
  0xFFE4C4,  // Amber
  0xFFFFFF   // Cool White
};

// Brightness levels: 0%, 25%, 50%, 75%, 100%
uint8_t brightnessLevels[] = {0, 64, 128, 191, 255};

int currentColor = 0;
int currentBrightness = 2; // Start at 100% brightness
int numColors = sizeof(colors) / sizeof(colors[0]);
int numBrightnessLevels = sizeof(brightnessLevels) / sizeof(brightnessLevels[0]);

// Button variables for color button
bool lastColorButtonState = HIGH;
bool currentColorButtonState = HIGH;
unsigned long lastColorDebounceTime = 0;

// Button variables for brightness button
bool lastBrightButtonState = HIGH;
bool currentBrightButtonState = HIGH;
unsigned long lastBrightDebounceTime = 0;

unsigned long debounceDelay = 50;

void setup() {
  Serial.begin(115200);
  
  // Initialize the strip
  strip.begin();
  strip.show(); // Initialize all pixels to 'off'
  
  // Set up button pins with internal pull-up
  pinMode(COLOR_BUTTON, INPUT_PULLUP);
  pinMode(BRIGHT_BUTTON, INPUT_PULLUP);
  
  // Set initial settings
  strip.setBrightness(brightnessLevels[currentBrightness]);
  setStripColor(colors[currentColor]);
}

void loop() {
  // Handle color button
  handleColorButton();
  
  // Handle brightness button
  handleBrightnessButton();
}

void handleColorButton() {
  bool reading = digitalRead(COLOR_BUTTON);
  
  if (reading != lastColorButtonState) {
    lastColorDebounceTime = millis();
  }
  
  if ((millis() - lastColorDebounceTime) > debounceDelay) {
    if (reading != currentColorButtonState) {
      currentColorButtonState = reading;
      
      if (currentColorButtonState == LOW) {
        currentColor = (currentColor + 1) % numColors;
        setStripColor(colors[currentColor]);
      }
    }
  }
  
  lastColorButtonState = reading;
}

void handleBrightnessButton() {
  bool reading = digitalRead(BRIGHT_BUTTON);
  
  if (reading != lastBrightButtonState) {
    lastBrightDebounceTime = millis();
  }
  
  if ((millis() - lastBrightDebounceTime) > debounceDelay) {
    if (reading != currentBrightButtonState) {
      currentBrightButtonState = reading;
      
      if (currentBrightButtonState == LOW) {
        currentBrightness = (currentBrightness + 1) % numBrightnessLevels;
        strip.setBrightness(brightnessLevels[currentBrightness]);
        setStripColor(colors[currentColor]);
      }
    }
  }
  
  lastBrightButtonState = reading;
}

void setStripColor(uint32_t color) {
  for (int i = 0; i < LED_COUNT; i++) {
    strip.setPixelColor(i, color);
  }
  strip.show();
}

// Helper function to convert hex color to RGB values
uint32_t hexToRGB(uint32_t hexColor) {
  uint8_t r = (hexColor >> 16) & 0xFF;
  uint8_t g = (hexColor >> 8) & 0xFF;
  uint8_t b = hexColor & 0xFF;
  return strip.Color(r, g, b);
}
