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
#define BMP_FILENAME "/00/00.bmp"

// Uncomment for some hack
#define TURBO_MODE

/*******************************************************************************
 * Start of Arduino_GFX setting
 ******************************************************************************/
#include <Arduino_GFX_Library.h>

#define GFX_BL DF_GFX_BL // default backlight pin, you may replace DF_GFX_BL to actual backlight pin

/* More data bus class: https://github.com/moononournation/Arduino_GFX/wiki/Data-Bus-Class */
Arduino_DataBus *bus = create_default_Arduino_DataBus();

/* More display class: https://github.com/moononournation/Arduino_GFX/wiki/Display-Class */
#ifdef TURBO_MODE
Arduino_GFX *gfx = new Arduino_ST7735(bus, DF_GFX_RST, 4 /* rotation */, false /* IPS */, 128 /* width */, 160 /* height */, 2 /* col offset 1 */, 1 /* row offset 1 */, 2 /* col offset 2 */, 1 /* row offset 2 */);
#else
Arduino_GFX *gfx = new Arduino_ST7735(bus, DF_GFX_RST, 2 /* rotation */, false /* IPS */, 128 /* width */, 160 /* height */, 2 /* col offset 1 */, 1 /* row offset 1 */, 2 /* col offset 2 */, 1 /* row offset 2 */);
#endif
/*******************************************************************************
 * End of Arduino_GFX setting
 ******************************************************************************/

#include <SD.h>

#include "BmpLiteClass.h"
static BmpLiteClass bmpClass;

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

  if (!SD.begin())
  {
    Serial.println(F("ERROR: File System Mount Failed!"));
    gfx->println(F("ERROR: File System Mount Failed!"));
  }
  else
  {
    unsigned long start = millis();

    File bmpFile = SD.open(BMP_FILENAME, FILE_READ);

    // read BMP file header
    bmpClass.draw(
        &bmpFile, bmpDrawCallback, false /* useBigEndian */,
        0 /* x */, 0 /* y */, gfx->width() /* widthLimit */, gfx->height() /* heightLimit */);

    bmpFile.close();

    Serial.print("Time used: ");
    Serial.println(millis() - start);
  }
}

void loop()
{
}
