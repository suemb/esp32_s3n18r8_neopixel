#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <Adafruit_VL53L0X.h>

#define LED_PIN 48       // YD-ESP32-S3 onboard WS2812 (IO48)
#define NUMPIXELS 1      // One RGB LED only


/* Refer Table 2-9. Peripheral Pin Assignment in esp32-s3 datasheet*/
#define I2C_SDA                     9     /* I2C Master SDA */
#define I2C_SCL                     10    /* I2C Master SCL */
#define I2C_SPEED_STNDRD_100000     100000
#define I2C_SPEED_FAST_400000       400000


void serial_init(){
  Serial.begin(115200);
  delay(3000);
  Serial.println("Serial operational...");
  delay(1000);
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

  /* Currently the default PINS from esp32s3/pins_arduino.h always gets used. Cannot override them, since TwoWire is already start by this point.*/
  //Wire.begin(0x29, I2C_SDA, I2C_SCL, I2C_SPEED_FAST_400000);

  if (!lox.begin()) {
    Serial.println(F("Failed to boot VL53L0X"));
    while(1);
  }
}


void setup() {
  serial_init();
  neo_init();
  tof_init();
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
  //neo_task();
  tof_task();
  delay(2000);
}