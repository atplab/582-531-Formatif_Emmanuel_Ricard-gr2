#include <Arduino.h>
#include <MicroOscSlip.h>
#include <FastLED.h>

#define MA_BROCHE_BOUTON 39
#define MA_BROCHE_ANGLE 32

MicroOscSlip<128> monOsc(&Serial);

CRGB monPixel;


void setup() {
  pinMode( MA_BROCHE_BOUTON , INPUT );
  Serial.begin(115200);
  FastLED.addLeds<WS2812, 27, GRB>(&monPixel, 1);
}

void loop() {

  int maLectureBouton = digitalRead( MA_BROCHE_BOUTON );
  int maLectureAnalogique = analogRead(MA_BROCHE_ANGLE);
  monOsc.sendInt( "/pot" , maLectureBouton );
  monOsc.sendInt("/but", maLectureAnalogique);


  delay(50);
  
  if (maLectureAnalogique > 2047.5) {
    monPixel = CRGB(0, 0, 255);
    FastLED.show();
  } else {
    monPixel = CRGB(255, 255, 0);
    FastLED.show();
  }
}