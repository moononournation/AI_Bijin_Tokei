/*******************************************************************************
 * Nano Bijin Tokei
 *
 * Setup steps:
 * 1. Change your LCD parameters in Arduino_GFX setting
 * 2. Convert image to BMP with ImageMagick:
 *    magick input.jpg -resize 128x160^ -gravity Center -extent 128x160 -alpha off -compress none -define bmp:subtype=RGB565 output.bmp
 * 3. Upload BMP file
 *   SD:
 *     copy all minute images with hour folder to SD card, and insert it to Nano Bijin Tokei
 ******************************************************************************/

 // Uncomment for some hack
#define TURBO_MODE

/*******************************************************************************
 * Start of Arduino_GFX setting
 * Arduino Nano, Micro and more: CS:  9, DC:  8, RST:  7, BL:  6, SCK: 13, MOSI: 11, MISO: 12
 ******************************************************************************/
#include <Arduino_GFX_Library.h>

#define GFX_BL DF_GFX_BL // default backlight pin, you may replace DF_GFX_BL to actual backlight pin

/* More data bus class: https://github.com/moononournation/Arduino_GFX/wiki/Data-Bus-Class */
Arduino_DataBus *bus = create_default_Arduino_DataBus();

/* More display class: https://github.com/moononournation/Arduino_GFX/wiki/Display-Class */
#ifdef TURBO_MODE
#define ROTATION 6
#else
#define ROTATION 0
#endif
// HX8347D IPS LCD 240x320
Arduino_GFX *gfx = new Arduino_HX8347D(bus, DF_GFX_RST, ROTATION, true /* IPS */);
// 1.8" REDTAB 128x160
// Arduino_GFX *gfx = new Arduino_ST7735(bus, DF_GFX_RST, ROTATION);
// 1.8" BLACKTAB 128x160
// Arduino_GFX *gfx = new Arduino_ST7735(bus, DF_GFX_RST, ROTATION, true /* IPS */, 128 /* width */, 160 /* height */, 2 /* col offset 1 */, 1 /* row offset 1 */, 2 /* col offset 2 */, 1 /* row offset 2 */, false /* BGR */);
// 1.8" GREENTAB A 128x160
// Arduino_GFX *gfx = new Arduino_ST7735(bus, DF_GFX_RST, ROTATION, false /* IPS */, 128 /* width */, 160 /* height */, 2 /* col offset 1 */, 1 /* row offset 1 */, 2 /* col offset 2 */, 1 /* row offset 2 */);
// 1.8" GREENTAB B 128x160
// Arduino_GFX *gfx = new Arduino_ST7735(bus, DF_GFX_RST, ROTATION, false /* IPS */, 128 /* width */, 160 /* height */, 2 /* col offset 1 */, 3 /* row offset 1 */, 2 /* col offset 2 */, 1 /* row offset 2 */);
// 1.8" Wide angle LCD 128x160
// Arduino_GFX *gfx = new Arduino_ST7735(bus, DF_GFX_RST, ROTATION, false /* IPS */, 128 /* width */, 160 /* height */, 0 /* col offset 1 */, 0 /* row offset 1 */, 0 /* col offset 2 */, 0 /* row offset 2 */, false /* BGR */);
/*******************************************************************************
 * End of Arduino_GFX setting
 ******************************************************************************/

#include <SD.h>

#include "BmpLiteClass.h"
static BmpLiteClass bmpClass;

// Date and time functions using a DS3231 RTC connected via I2C and Wire lib
#include "RTClib.h"
RTC_DS3231 rtc;

// pixel drawing callback
static void bmpDrawCallback(int16_t x, int16_t y, uint16_t *bitmap, int16_t w, int16_t h)
{
  // Serial.printf("Draw pos = %d, %d. size = %d x %d\n", x, y, w, h);
#ifdef TURBO_MODE
  bus->beginWrite();
  bus->writePixels(bitmap, w);
  bus->endWrite();
#else
  gfx->draw16bitRGBBitmap(x, y, bitmap, w, h);
#endif
}

void setup()
{
#ifdef DEV_DEVICE_INIT
  DEV_DEVICE_INIT();
#endif

  Serial.begin(115200);
  // Serial.setDebugOutput(true);
  // while(!Serial);
  Serial.println("Arduino_GFX BMP Image Viewer example");

  // Init Display
  if (!gfx->begin())
  {
    Serial.println("gfx->begin() failed!");
  }
  gfx->fillScreen(RGB565_BLACK);

#ifdef GFX_BL
  pinMode(GFX_BL, OUTPUT);
  digitalWrite(GFX_BL, HIGH);
#endif

  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
  }

  if (!SD.begin())
  {
    Serial.println(F("ERROR: File System Mount Failed!"));
    gfx->println(F("ERROR: File System Mount Failed!"));
  }
}

int last_minute_show = -1;
char path_buf[11];
void loop()
{
    DateTime now = rtc.now();

    if (last_minute_show != now.minute()) {
      snprintf(path_buf, sizeof(path_buf), "/%02d/%02d.bmp", now.hour(), now.minute());
      Serial.println(path_buf);

      unsigned long start = millis();

      File bmpFile = SD.open(path_buf, FILE_READ);

      // read BMP file header
      bmpClass.draw(
          &bmpFile, bmpDrawCallback, false /* useBigEndian */,
          0 /* x */, 0 /* y */, gfx->width() /* widthLimit */, gfx->height() /* heightLimit */);

      bmpFile.close();

      Serial.print("Time used: ");
      Serial.println(millis() - start);

      last_minute_show = now.minute();
    }

    delay(1000);
}
