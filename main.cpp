#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <FastLED.h>
#define LED_PIN PA7
#define NUM_LEDS 30
#define BRIGHTNESS 80
CRGB leds[NUM_LEDS];
void tareaAnimacion(void *pvParameters) {
    uint8_t color = 0;
    for (;;) {
        fill_rainbow(leds, NUM_LEDS, color, 7);
        FastLED.show();
        color++;
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
void tareaParpadeo(void *pvParameters) {
    for (;;) {
        digitalWrite(PC13, LOW);
        vTaskDelay(pdMS_TO_TICKS(500));
        digitalWrite(PC13, HIGH);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
void setup() {
    pinMode(PC13, OUTPUT);
    FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
    FastLED.setBrightness(BRIGHTNESS);
    FastLED.clear();
    FastLED.show();
    xTaskCreate(tareaAnimacion, "Animacion", 512, NULL, 1, NULL);
    xTaskCreate(tareaParpadeo, "Parpadeo", 256, NULL, 1, NULL);
    vTaskStartScheduler();
}
void loop() {}
