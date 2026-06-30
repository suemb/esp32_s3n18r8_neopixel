#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <Adafruit_VL53L0X.h>

#define LED_PIN 48       // YD-ESP32-S3 onboard WS2812 (IO48)
#define NUMPIXELS 1      // One RGB LED only


/* Refer Table 2-9. Peripheral Pin Assignment in esp32-s3 datasheet*/
#define BOARD_PIN_9   4 /* SDA=GPIO4 */
#define BOARD_PIN_10  5 /* SCL=GPIO5 */



void serial_init(){
  Serial.begin(115200);
  delay(1500);
  Serial.println("Serial operational...");
}

Adafruit_NeoPixel pixels(NUMPIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);
/* @assumes serial is working */
void neo_init(){
  pixels.begin(); 
  pixels.setBrightness(10); // Brightness (0~255)
  Serial.println("neo started with brightness 100");
}

Adafruit_VL53L0X lox = Adafruit_VL53L0X();
void tof_init(){  
  Serial.println("Adafruit VL53L0X test");
  // Optional: Remap I2C to custom pins (e.g., SDA=GPIO4, SCL=GPIO5)
  Wire.setPins(BOARD_PIN_9, BOARD_PIN_10);

  if (!lox.begin()) {
    Serial.println(F("Failed to boot VL53L0X"));
    while(1);
  }
}


void setup() {
  serial_init();
  neo_init();

 // @TODO(mosa) Fix i2c error.
 //tof_init();
}

uint32_t Wheel(byte pos) {
  pos = 255 - pos;
  if(pos < 85) {
    return pixels.Color(255 - pos * 3, 0, pos * 3);
  } else if(pos < 170) {
    pos -= 85;
    return pixels.Color(0, pos * 3, 255 - pos * 3);
  } else {
    pos -= 170;
    return pixels.Color(pos * 3, 255 - pos * 3, 0);
  }
}

void neo_task(){
  for(int i = 0; i < 256; i++) {
    pixels.setPixelColor(0, Wheel(i));
    pixels.show();
  }
}


void tof_task(){
  VL53L0X_RangingMeasurementData_t measure;
    
  Serial.print("Reading a measurement... ");
  lox.rangingTest(&measure, false); // pass in 'true' to get debug data printout!

  if (measure.RangeStatus != 4) {  // phase failures have incorrect data
    Serial.print("Distance (mm): "); Serial.println(measure.RangeMilliMeter);
  } else {
    Serial.println(" out of range ");
  }
}


void heartbeatprint_task(){
    Serial.print(".");
}

void loop() {
  heartbeatprint_task();
  neo_task();
  //tof_task();
  delay(100);
}