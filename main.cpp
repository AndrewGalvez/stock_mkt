#include "raylib.h"
#include "utils.hpp"

float getStockX(int i) { return i * (320 / 15.0f) + 5; }

float getStockY(int val) { return (120 + (val - 10) * 10); }

int main() {
  InitWindow(600, 450, "Stock Market");

  SetTargetFPS(60);

  SetWindowState(FLAG_WINDOW_RESIZABLE);
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);

  InitAudioDevice();

  RenderTexture2D target = LoadRenderTexture(320, 240);

  int money = 100;
  int shares = 0;
  int shareValue = 10;
  int prevShareValue[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

  while (!WindowShouldClose()) {
    prevShareValue[0] = prevShareValue[1];
    prevShareValue[1] = prevShareValue[2];
    prevShareValue[2] = prevShareValue[3];
    prevShareValue[3] = prevShareValue[4];
    prevShareValue[4] = prevShareValue[5];
    prevShareValue[5] = prevShareValue[6];
    prevShareValue[6] = prevShareValue[7];
    prevShareValue[7] = prevShareValue[8];
    prevShareValue[8] = prevShareValue[9];
    prevShareValue[9] = shareValue;

    ClearBackground(WHITE);

    BeginTextureMode(target);
    ClearBackground(DARKGRAY);

    for (int i = 0; i < 10; i++) {
      if (i > 0)
        DrawLineEx({getStockX(i - 1) + 5, getStockY(prevShareValue[i - 1]) + 5},
                   {getStockX(i) + 5, getStockY(shareValue) + 5}, 2, GREEN);

      DrawRectangle(getStockX(i), getStockY(shareValue), 10, 10, GREEN);
    }

    EndTextureMode();

    BeginDrawing();
    DrawRenderTexture(target, 320, 240);
    DrawFPS(0, 0);
    EndDrawing();
  }

  UnloadRenderTexture(target);

  CloseWindow();
  return 0;
}
