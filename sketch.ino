#include <Arduino.h>
#include <FastLED.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#define LED_PIN 18
#define NUM_LEDS 30
#define BRIGHTNESS 255

CRGB leds[NUM_LEDS];

// Tarea de animacion RGB
void tareaAnimacion(void *pvParameters) {
    uint8_t color = 0;

    for (;;) {
        fill_rainbow(leds, NUM_LEDS, color, 7);
        FastLED.show();
        color++;

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

// Tarea de parpadeo
void tareaParpadeo(void *pvParameters) {
    for (;;) {
        digitalWrite(2, HIGH);
        vTaskDelay(pdMS_TO_TICKS(500));

        digitalWrite(2, LOW);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void setup() {
    Serial.begin(115200);
    pinMode(2, OUTPUT);

    FastLED.addLeds<WS2812B, LED_PIN, GRB>(
        leds, NUM_LEDS
    );

    FastLED.setBrightness(BRIGHTNESS);

    xTaskCreate(tareaAnimacion, "Animacion",
                4096, NULL, 1, NULL);

    xTaskCreate(tareaParpadeo, "Parpadeo",
                2048, NULL, 1, NULL);
}

void loop() {
    delay(1000);
}