/*******************************************************************************
 * BMP Lite Class
 * Support RGB565 16-bit bitmap only
 *
 * Rewrite from: https://github.com/Jaycar-Electronics/Arduino-Picture-Frame.git
 ******************************************************************************/
#ifndef _BMP_LITE_CLASS_H_
#define _BMP_LITE_CLASS_H_

#include <SD.h>

alignas(uint16_t) static uint8_t BmBuf[64];

typedef void(BMP_DRAW_CALLBACK)(int16_t x, int16_t y, uint16_t *bitmap, int16_t w, int16_t h);

class BmpLiteClass
{
public:
    bool draw(
        File *f, BMP_DRAW_CALLBACK *bmpDrawCallback, bool useBigEndian,
        int16_t x, int16_t y, int16_t widthLimit, int16_t heightLimit)
    {
        if (!f || !bmpDrawCallback || widthLimit <= 0 || heightLimit <= 0)
        {
            return false;
        }

        _bmpDrawCallback = bmpDrawCallback;
        _useBigEndian = useBigEndian;
        _heightLimit = heightLimit;

        if (!getbmpparms(f))
        {
            Serial.println(F("BMP header read failed."));
            return false;
        }

        Serial.print(F("bmtype: "));
        Serial.print(bmtype);
        Serial.print(F(", bmwidth: "));
        Serial.print(bmwidth);
        Serial.print(F(", bmheight: "));
        Serial.print(bmheight);
        Serial.print(F(", bmbpp: "));
        Serial.print(bmbpp);
        Serial.print(F(", bmcompression: "));
        Serial.println(bmcompression);

        // validate bitmap
        if ((bmtype == 19778) && (bmwidth > 0) && (bmheight > 0) &&
            (bmbpp == 16) && (bmcompression == 3))
        {
            int16_t u = (bmwidth < widthLimit) ? x + (widthLimit - bmwidth) / 2 : x;
            int16_t v = (bmheight < heightLimit) ? y + (heightLimit - bmheight) / 2 : y;
            uint32_t xend = (bmwidth > (uint32_t)widthLimit) ? (uint32_t)widthLimit : bmwidth;

            drawbmRgb565(f, u, v, xend, widthLimit);
            return true;
        }

        Serial.println(F("Unsupported BMP format."));
        return false;
    }

private:
    bool getbmpparms(File *f)
    {
        f->seek(0);
        if (f->read(BmBuf, 34) != 34)
        {
            return false;
        }

        bmtype = readLE16(BmBuf + 0);
        bmdataptr = readLE32(BmBuf + 10);

        if (bmtype != 19778 || bmdataptr < 14)
        {
            return false;
        }

        bmhdrsize = readLE32(BmBuf + 14);
        if (bmhdrsize < 40)
        {
            return false;
        }

        bmwidth = (uint32_t)readLE32(BmBuf + 18);
        int32_t signedHeight = (int32_t)readLE32(BmBuf + 22);
        if (signedHeight == INT32_MIN)
        {
            return false;
        }
        bmheight = signedHeight < 0 ? (uint32_t)-signedHeight : (uint32_t)signedHeight;
        bmtopdown = signedHeight < 0;
        uint16_t bmplanes = readLE16(BmBuf + 26);
        bmbpp = readLE16(BmBuf + 28);
        bmcompression = readLE32(BmBuf + 30);

        return bmplanes == 1;
    }

    // draw 16-bit colour (RGB565) bitmap
    void drawbmRgb565(File *f, int16_t u, int16_t v, uint32_t xend, int16_t widthLimit)
    {
        bmbpl = (uint32_t)(((bmbpp * bmwidth + 31) / 32) * 4);

        uint32_t sourceX = bmwidth > (uint32_t)widthLimit
                               ? (bmwidth - (uint32_t)widthLimit) / 2
                               : 0;

        uint32_t drawHeight = bmheight > (uint32_t)_heightLimit ? (uint32_t)_heightLimit : bmheight;
        uint32_t sourceY = bmheight > (uint32_t)_heightLimit ? (bmheight - (uint32_t)_heightLimit) / 2 : 0;
        int16_t drawY = v;

        for (uint32_t dy = drawHeight; dy > 0; dy--)
        {
            uint32_t outputRow = dy - 1;
            uint32_t sourceRow = bmtopdown
                                     ? sourceY + outputRow
                                     : bmheight - 1 - sourceY - outputRow;
            uint32_t offset = bmdataptr + sourceRow * bmbpl + sourceX * 2;
            f->seek(offset);

            for (uint32_t x = 0; x < xend;)
            {
                uint32_t chunkWidth = xend - x;
                if (chunkWidth > sizeof(BmBuf) / 2)
                {
                    chunkWidth = sizeof(BmBuf) / 2;
                }

                uint16_t *bmpRow = (uint16_t *)BmBuf;
                if (_useBigEndian)
                {
                    for (uint32_t i = 0; i < chunkWidth; i++)
                    {
                        int lo = f->read();
                        int hi = f->read();
                        if (lo < 0 || hi < 0)
                        {
                            return;
                        }
                        bmpRow[i] = (uint16_t)((uint16_t)hi | ((uint16_t)lo << 8));
                    }
                }
                else if (f->read(BmBuf, chunkWidth * 2) != chunkWidth * 2)
                {
                    return;
                }

                _bmpDrawCallback(u + x, drawY + outputRow, bmpRow, (int16_t)chunkWidth, 1);
                x += chunkWidth;
            }
        }
    }

    static uint16_t readLE16(const uint8_t *p)
    {
        return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
    }

    static uint32_t readLE32(const uint8_t *p)
    {
        return (uint32_t)p[0] |
               ((uint32_t)p[1] << 8) |
               ((uint32_t)p[2] << 16) |
               ((uint32_t)p[3] << 24);
    }

    BMP_DRAW_CALLBACK *_bmpDrawCallback;
    bool _useBigEndian;
    int16_t _heightLimit;

    uint16_t bmtype;
    uint32_t bmdataptr;
    uint32_t bmhdrsize, bmwidth, bmheight, bmbpp, bmcompression;
    uint32_t bmbpl;
    bool bmtopdown;
};

#endif // _BMPCLASS_H_
