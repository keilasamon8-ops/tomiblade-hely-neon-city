#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <psptypes.h>
#include <string.h>

PSP_MODULE_INFO("Tomiblade y Hely", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define W 480
#define H 272
#define STRIDE 512

static unsigned int screen[STRIDE * H]
    __attribute__((aligned(16)));

static int playerX = 240;
static int playerY = 150;
static int character = 0;

void rectangle(int x, int y, int w, int h, unsigned int color) {
    for (int j = y; j < y + h; j++) {
        for (int i = x; i < x + w; i++) {
            if (i >= 0 && i < W && j >= 0 && j < H) {
                screen[j * STRIDE + i] = color;
            }
        }
    }
}

int main(void) {
    SceCtrlData pad;

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    sceDisplaySetMode(0, W, H);
    sceDisplaySetFrameBuf(
        screen,
        STRIDE,
        PSP_DISPLAY_PIXEL_FORMAT_8888,
        PSP_DISPLAY_SETBUF_IMMEDIATE
    );

    while (1) {
        memset(screen, 0, sizeof(screen));

        sceCtrlReadBufferPositive(&pad, 1);

        if (pad.Buttons & PSP_CTRL_LEFT) playerX -= 3;
        if (pad.Buttons & PSP_CTRL_RIGHT) playerX += 3;
        if (pad.Buttons & PSP_CTRL_UP) playerY -= 3;
        if (pad.Buttons & PSP_CTRL_DOWN) playerY += 3;

        if (pad.Buttons & PSP_CTRL_CIRCLE) {
            character = 1 - character;
        }

        if (pad.Buttons & PSP_CTRL_START) {
            sceKernelExitGame();
        }

        if (playerX < 10) playerX = 10;
        if (playerX > 450) playerX = 450;
        if (playerY < 40) playerY = 40;
        if (playerY > 230) playerY = 230;

        /* Ciudad nocturna */
        rectangle(0, 0, W, H, 0x00101020);

        /* Edificios */
        rectangle(15, 45, 65, 130, 0x00303050);
        rectangle(100, 30, 70, 145, 0x00404060);
        rectangle(330, 40, 60, 135, 0x00404060);
        rectangle(405, 55, 60, 120, 0x00303050);

        /* Ventanas */
        for (int x = 25; x < 65; x += 20)
            for (int y = 60; y < 160; y += 25)
                rectangle(x, y, 8, 10, 0x0000FFFF);

        for (int x = 110; x < 155; x += 20)
            for (int y = 45; y < 160; y += 25)
                rectangle(x, y, 8, 10, 0x00FF00FF);

        /* Carretera */
        rectangle(0, 180, W, 92, 0x00202020);
        rectangle(0, 222, W, 3, 0x00FFFFFF);

        /* Coche */
        rectangle(350, 195, 65, 25, 0x00AA00FF);
        rectangle(360, 188, 40, 12, 0x00CCCCFF);

        /* Personaje */
        rectangle(playerX, playerY, 20, 30,
                  character ? 0x00AA00FF : 0x00FF6600);

        rectangle(playerX + 5, playerY - 9, 10, 10,
                  0x00FFCC99);

        /* Indicador de personaje */
        rectangle(10, 10, 150, 8,
                  character ? 0x00AA00FF : 0x000066FF);

        sceDisplayWaitVblankStart();
    }

    return 0;
}
