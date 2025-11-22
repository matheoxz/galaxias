#include <Adafruit_NeoPixel.h>
#include <DHT.h>

// Configuration
#define LED_PIN 18
#define DHT_PIN 21
#define NUM_LEDS 179
#define DHT_TYPE DHT22

// Initialize components
Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);
DHT dht(DHT_PIN, DHT_TYPE);

// Animation variables
unsigned long previousMillis = 0;
const long interval = 50;
int wavePosition = 0;

uint8_t calculateBrightness(float humidity);
uint32_t calculateTemperatureColor(float temperature);
void updateWaveAnimation(uint32_t baseColor, uint8_t baseBrightness);

void setup() {
  Serial.begin(115200);
  strip.begin();
  strip.show();
  dht.begin();
  
  Serial.println("Started!");
}

void loop() {
  unsigned long currentMillis = millis();
  
  // Read sensor data
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  
  // Check if readings are valid
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
    
    for(int i = 0; i < NUM_LEDS; i++) {
      strip.setPixelColor(i, strip.Color(50, 0, 0));
    }
    strip.show();
    delay(2000);
    return;
  }
  
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print("°C, Humidity: ");
  Serial.print(humidity);
  Serial.println("%");
  
  // Calculate colors based on temperature and humidity
  uint32_t baseColor = calculateTemperatureColor(temperature);
  uint8_t brightness = calculateBrightness(humidity);
  
  // Update animation
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    updateWaveAnimation(baseColor, brightness);
  }
  
  delay(100); // Short delay between sensor readings
}

uint32_t calculateTemperatureColor(float temperature) {
  // Cold temperatures (12°C to 22°C) - Blue range
  if (temperature <= 22.0) {
    // Map temperature from 12-22°C to blue intensity (255-0)
    float coldRange = constrain(temperature, 12.0, 22.0);
    uint8_t blueValue = map(coldRange, 12.0, 22.0, 255, 100);
    return strip.Color(0, 0, blueValue);
  }
  // Hot temperatures (29°C and above) - Red range
  else if (temperature >= 29.0) {
    // Map temperature from 29°C+ to red intensity (100-255)
    uint8_t redValue = map(constrain(temperature, 29.0, 40.0), 29.0, 40.0, 100, 255);
    return strip.Color(redValue, 0, 0);
  }
  // Transition range (22°C to 29°C) - Blue to Red transition
  else {
    uint8_t redValue = map(temperature, 22.0, 29.0, 0, 200);
    uint8_t blueValue = map(temperature, 22.0, 29.0, 100, 0);
    return strip.Color(redValue, 0, blueValue);
  }
}

uint8_t calculateBrightness(float humidity) {
  // Map humidity from 0-100% to brightness 30-255
  // Higher humidity = higher brightness + more blue
  return map(constrain(humidity, 0, 100), 0, 100, 30, 255);
}

void updateWaveAnimation(uint32_t baseColor, uint8_t baseBrightness) {
  // Extract RGB components from base color
  uint8_t r = (baseColor >> 16) & 0xFF;
  uint8_t g = (baseColor >> 8) & 0xFF;
  uint8_t b = baseColor & 0xFF;
  
  // Add humidity-based blue component
  uint8_t humidityGreen = map(constrain(baseBrightness, 30, 255), 30, 255, 0, 50);
  g = min(255, g + humidityGreen);
  
  // Apply base brightness
  r = (r * baseBrightness) / 255;
  g = (g * baseBrightness) / 255;
  b = (b * baseBrightness) / 255;
  
  // Create wave pattern
  for (int i = 0; i < NUM_LEDS; i++) {
    // Calculate distance from wave position
    int distance = abs(i - wavePosition);
    if (distance > NUM_LEDS / 2) {
      distance = NUM_LEDS - distance;
    }
    
    // Calculate wave brightness (brighter at wave center)
    float waveFactor;
    if (distance <= 5) {
      waveFactor = 1.0 - (distance * 0.15);
    } else if (distance <= 15) {
      waveFactor = 0.25 - ((distance - 5) * 0.025);
    } else {
      waveFactor = 0.1;
    }
    
    uint8_t waveR = r * waveFactor;
    uint8_t waveG = g * waveFactor;
    uint8_t waveB = b * waveFactor;
    
    strip.setPixelColor(i, strip.Color(waveR, waveG, waveB));
  }
  
  wavePosition = (wavePosition + 1) % NUM_LEDS;
  strip.show();
}