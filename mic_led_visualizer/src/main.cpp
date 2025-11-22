#include <driver/i2s.h>
#include <Adafruit_NeoPixel.h>
#include "ESP32_fft.h"
#include "fft_signal.h"

// ===== LED Strip Configuration =====
#define LED_PIN GPIO_NUM_18
#define NUM_LEDS 1200  // Number of LEDs in the strip
#define NOISE_THRESHOLD 1000.0f

Adafruit_NeoPixel strip = Adafruit_NeoPixel(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// ===== I2S Microphone Configuration =====
#define I2S_MIC_SCK GPIO_NUM_26
#define I2S_MIC_WS GPIO_NUM_22
#define I2S_MIC_SD GPIO_NUM_21

#define SAMPLE_BUFFER_SIZE 2048
#define SAMPLE_RATE 16000
#define BANDS 400

#define I2S_MIC_CHANNEL I2S_CHANNEL_FMT_ONLY_LEFT

i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_I2S_MSB,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 4,
    .dma_buf_len = SAMPLE_BUFFER_SIZE,
    .use_apll = false,
    .tx_desc_auto_clear = false,
    .fixed_mclk = 0};

i2s_pin_config_t i2s_mic_pins = {
    .bck_io_num = I2S_MIC_SCK,
    .ws_io_num = I2S_MIC_WS,
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num = I2S_MIC_SD};

int32_t raw_samples[SAMPLE_BUFFER_SIZE];

// ===== FFT Data Arrays =====
float fft_input[SAMPLE_BUFFER_SIZE];
float fft_output[SAMPLE_BUFFER_SIZE];
float max_magnitude = 0.0f;

ESP_fft FFT(SAMPLE_BUFFER_SIZE, SAMPLE_RATE, FFT_REAL, FFT_FORWARD, fft_input, fft_output);
// ===== Function Prototypes =====
void processAudio();
bool readAudioSamples();
void updateLEDs();
uint32_t calculateColor(int band, int totalBands, double magnitude);

void setup() {
  Serial.begin(115200);
  
  // Initialize LED strip
  strip.begin();
  for (int i = 0; i < NUM_LEDS; i ++){
    strip.setPixelColor(i, strip.Color(255, 255, 255));
    strip.show();
    delay(5);
  }
  
  // Initialize I2S microphone
  i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &i2s_mic_pins);
  
  Serial.println("Setup complete!");
}

void loop() {
  if (readAudioSamples()) {
    processAudio();
    updateLEDs();
  }
  delay(10);
}

// ===== Function Implementations =====
bool readAudioSamples() {
  size_t bytes_read = 0;
  i2s_read(I2S_NUM_0, raw_samples, sizeof(int32_t) * SAMPLE_BUFFER_SIZE, &bytes_read, portMAX_DELAY);
  int samples_read = bytes_read / sizeof(int32_t);

  //Serial.println("Raw Samples:");
  //Serial.print("[");
  for (int i = 0; i < samples_read; i++)
  {
    //Serial.printf("%ld, ", raw_samples[i]);
    if (abs(raw_samples[i]) < NOISE_THRESHOLD) {
      fft_input[i] = 0;
      continue;
    }

    fft_input[i] = static_cast<float>(raw_samples[i]);
  }
  //Serial.println("]");

  return samples_read > 0;
}


int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

int largest(int arr[], int n) {
    qsort(arr, n, sizeof(int), compare);
    return arr[n - 1];
}

void processAudio() {
  FFT.removeDC();
  FFT.hammingWindow();
  
  FFT.execute();
  FFT.complexToMagnitude();

  float new_max_magnitude = largest((int*)fft_output, SAMPLE_BUFFER_SIZE / 2);

  if (new_max_magnitude > max_magnitude) {
    max_magnitude = new_max_magnitude;
  } else {
    max_magnitude *= 0.777f; // Decay factor
    if (max_magnitude < 1.0f) {
      max_magnitude = 1.0f; // Prevent division by zero
    }
  }
  // Normalize magnitudes
  for (int i = 0; i < SAMPLE_BUFFER_SIZE / 2; i++) {
    fft_output[i] /= max_magnitude;
  }
}

uint32_t calculateColor(int band, float magnitude) {
  // Map magnitude to brightness
  int hue = map(band, 1, BANDS, 0, 65535); // Full HSV hue range
  float brightness = min(magnitude, 1.0f);
  
  return strip.ColorHSV(hue, (brightness * 1.8f) * 255, brightness * 255);
}

void updateLEDs() {
  // Clear LED strip
  strip.clear();
  // Update LEDs based on FFT output
  int binsPerBand = (SAMPLE_BUFFER_SIZE / 2) / BANDS;
  int ledsPerBand = NUM_LEDS / BANDS;

  for (int band = 1; band <= BANDS; band++) {
    float magnitude = 0.0f;

    for (int bin = band * binsPerBand; bin < (band + 1) * binsPerBand; bin++) {
      magnitude += fft_output[bin];
    }
    magnitude /= binsPerBand; // Average magnitude for the band

    uint32_t color = calculateColor(band, magnitude);

    for (int led = (band-1) * ledsPerBand; led < band * ledsPerBand; led++) {
      strip.setPixelColor(led, color);
      strip.sine8(led * 16); // Optional: add a sine wave effect based on LED position
    }
  }
  strip.show();
}