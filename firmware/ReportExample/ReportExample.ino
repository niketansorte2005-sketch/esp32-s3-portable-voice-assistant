// Archival sketch transcribed from Group 07 mini-project report, section 3.3.
// This is a text-prompt demonstration, not the full hardware voice firmware.

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include "driver/i2s.h"

/* ================= WIFI CONFIG ================= */

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

/* =============== GEMINI API CONFIG =============== */

String apiKey = "YOUR_GEMINI_API_KEY";
String endpoint =
"https://generativelanguage.googleapis.com/v1beta/models/gemini-pro:generateContent?key=";

/* ================= OLED CONFIG ================= */

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

/* ================= I2S MIC CONFIG ================= */

#define I2S_WS 5
#define I2S_SD 6
#define I2S_SCK 4

#define SAMPLE_RATE 16000
#define BUFFER_SIZE 1024

int16_t audioBuffer[BUFFER_SIZE];

/* ================= STATUS LED ================= */

#define STATUS_LED 2

/* ================= FUNCTION DECLARATIONS ================= */

void connectWiFi();
void setupI2SMic();
String sendToGemini(String inputText);
void updateOLED(String msg);

/* ================= SETUP ================= */

void setup()
{
    Serial.begin(115200);

    pinMode(STATUS_LED, OUTPUT);

    Wire.begin(8, 9);

    display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    updateOLED("BOOTING");

    connectWiFi();

    setupI2SMic();

    updateOLED("READY");
}

/* ================= LOOP ================= */

void loop()
{
    digitalWrite(STATUS_LED, HIGH);

    updateOLED("LISTENING");

    delay(2000);

    String userInput = "Hello Gemini";

    updateOLED("PROCESSING");

    String response = sendToGemini(userInput);

    Serial.println(response);

    updateOLED("RESPONDING");

    delay(4000);

    updateOLED("READY");

    delay(2000);
}

/* ================= WIFI FUNCTION ================= */

void connectWiFi()
{
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println("WiFi Connected");
}

/* ================= I2S MIC SETUP ================= */

void setupI2SMic()
{
    i2s_config_t config =
    {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
        .sample_rate = SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
        .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
        .communication_format = I2S_COMM_FORMAT_I2S,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = 6,
        .dma_buf_len = BUFFER_SIZE,
        .use_apll = false
    };

    i2s_pin_config_t pins =
    {
        .bck_io_num = I2S_SCK,
        .ws_io_num = I2S_WS,
        .data_out_num = I2S_PIN_NO_CHANGE,
        .data_in_num = I2S_SD
    };

    i2s_driver_install(I2S_NUM_0, &config, 0, NULL);
    i2s_set_pin(I2S_NUM_0, &pins);
}

/* ================= GEMINI API FUNCTION ================= */

String sendToGemini(String inputText)
{
    HTTPClient http;

    http.begin(endpoint + apiKey);

    http.addHeader("Content-Type", "application/json");

    StaticJsonDocument<1024> doc;

    doc["contents"][0]["parts"][0]["text"] = inputText;

    String requestBody;

    serializeJson(doc, requestBody);

    int httpResponseCode = http.POST(requestBody);

    String response = "";

    if (httpResponseCode > 0)
    {
        response = http.getString();
    }

    http.end();

    return response;
}

/* ================= OLED FUNCTION ================= */

void updateOLED(String msg)
{
    display.clearDisplay();

    display.setTextSize(2);
    display.setCursor(0, 20);

    display.println(msg);

    display.display();
}
