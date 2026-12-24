#include <stdint.h>
#include <switch.h>

#define FB_WIDTH  1280
#define FB_HEIGHT 720
#define MAKE_RGBA(r, g, b) ((0xFFu << 24) | ((u32)(b) << 16) | ((u32)(g) << 8) | (u32)(r))

int main(int argc, char* argv[])
{
    NWindow* win = nwindowGetDefault();
    Framebuffer fb;
    framebufferCreate(&fb, win, FB_WIDTH, FB_HEIGHT, PIXEL_FORMAT_RGBA_8888, 2);
    framebufferMakeLinear(&fb);

    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);

    // Standard screen test colors
    const u32 colors[] = {
        MAKE_RGBA(255, 0,   0),   // Red (تست ساب‌پیکسل قرمز)
        MAKE_RGBA(0,   255, 0),   // Green (تست ساب‌پیکسل سبز)
        MAKE_RGBA(0,   0,   255), // Blue (تست ساب‌پیکسل آبی)
        MAKE_RGBA(255, 255, 255), // White (تست پیکسل سوخته / یکنواختی نور)
        MAKE_RGBA(0,   0,   0),   // Black (تست نشت نور / Backlight Bleed)
        MAKE_RGBA(255, 255, 0),   // Yellow
        MAKE_RGBA(0,   255, 255), // Cyan
        MAKE_RGBA(255, 0,   255), // Magenta
        MAKE_RGBA(128, 128, 128)  // 50% Gray (تست یکدستی پنل)
    };
    const int numColors = sizeof(colors) / sizeof(colors[0]);
    int currentColor = 0;

    while (appletMainLoop())
    {
        padUpdate(&pad);
        u64 kDown = padGetButtonsDown(&pad);

        if (kDown & HidNpadButton_Plus)
            break;

        if (kDown & HidNpadButton_A)
            currentColor = (currentColor + 1) % numColors;

        if (kDown & HidNpadButton_B)
            currentColor = (currentColor - 1 + numColors) % numColors;

        u32 stride;
        u32* framebuf = (u32*)framebufferBegin(&fb, &stride);
        u32 color = colors[currentColor];
        u32 stridePixels = stride / sizeof(u32);

        for (u32 y = 0; y < FB_HEIGHT; y++)
        {
            u32* row = framebuf + y * stridePixels;
            for (u32 x = 0; x < FB_WIDTH; x++)
            {
                row[x] = color;
            }
        }

        framebufferEnd(&fb);
    }

    framebufferClose(&fb);
    return 0;
}
