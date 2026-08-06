#include <Adafruit_NeoPixel.h>

#define PIN 6
#define NUMPIXELS 4
Adafruit_NeoPixel strip(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);
void setup(){
strip.begin();
strip.show();
}
void loop(){
  for (int i=0;1 < NUMPIXELS; i++){
strip.setPixelColor(i, strip. Color (255, 0,0));
strip.show();
delay(200);
  }
delay(500);
strip.clear();
strip.show();
delay(300);
  
  for (int i=0;1 <NUMPIXELS; i++) {
strip.setPixelColor(i, strip. Color (0, 255, 0));
strip.show();
delay(200);
  }
delay(500);
strip.clear();
strip.show();
delay (300);
// Blue chase
  for (int i =0;i<NUMPIXELS ;i++) {
strip.setPixelColor(i, strip.Color (0, 0, 255));
strip.show();
delay(200);
  }
delay (500);
strip.clear();
strip.show();
delay(500);
}