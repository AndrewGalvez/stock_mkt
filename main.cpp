#include "raylib.h"
#include "utils.hpp"
#include <string>

float getStockX(int i) { return i * (320 / 15.0f) + 5; }

float getStockY(int val, int globalStockArray[10], int globalArraySize = 10) {
  if (!globalStockArray)
    return 240 - (val * 2); // Fallback
  int minVal = globalStockArray[0], maxVal = globalStockArray[0];
  for (int i = 1; i < globalArraySize; i++) {
    if (globalStockArray[i] < minVal)
      minVal = globalStockArray[i];
    if (globalStockArray[i] > maxVal)
      maxVal = globalStockArray[i];
  }
  return (maxVal == minVal)
             ? 120
             : 240 - (((float)(val - minVal) / (float)(maxVal - minVal)) *
                          200.0f +
                      20.0f);
}

void updateStockArray(int (&prevShareValue)[10], int n) {
  for (int i = 0; i < 9; i++)
    prevShareValue[i] = prevShareValue[i + 1];
  prevShareValue[9] = n;
};

int main() {
  InitWindow(1000, 750, "Stock Market");

  SetTargetFPS(60);

  SetWindowState(FLAG_WINDOW_RESIZABLE);
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);

  InitAudioDevice();

  Music music = LoadMusicStream("music.mp3");
  bool music_enabled = true;
  Shader gshader = LoadShader(0, "shaders/grain.fs");

  RenderTexture2D target = LoadRenderTexture(320, 240);

  int startingMoney = 40;
  int money = startingMoney;
  int profit = 0;
  int shares = 0;
  int shareValue = 1;
  int prevShareValue[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  int updateInterval = 5;
  int updateIntervalBase = 30;

  const char *input_hints[3] = {"B: Buy 1", "S: Sell 1", "T: Toggle Music"};

  PlayMusicStream(music);
  while (!WindowShouldClose()) {
    if (music_enabled)
      UpdateMusicStream(music);

    if (IsKeyPressed(KEY_B) && money >= shareValue) {
      money -= shareValue;
      shares++;
    } else if (IsKeyPressed(KEY_S) && shares > 0) {
      shares--;
      money += shareValue;
    } else if (IsKeyPressed(KEY_T)) {
      music_enabled = !music_enabled;
      if (music_enabled)
        ResumeMusicStream(music);
      else
        PauseMusicStream(music);
    }

    profit = money - startingMoney;

    updateInterval--;
    if (updateInterval == 0) {
      updateInterval = updateIntervalBase;

      if (shareValue >= 4) {
        shareValue += GetRandomValue(-4, 4);
      } else {
        shareValue += GetRandomValue(0, 4);
      }
      updateStockArray(prevShareValue, shareValue);
    }

    ClearBackground(WHITE);

    BeginTextureMode(target);
    ClearBackground(DARKGRAY);

    std::string money_txt = "Money:\n\t\t" + std::to_string(money) + '$';
    std::string shares_txt = "Shares:\n\t\t" + std::to_string(shares);
    std::string profit_txt = "Profit:\n\t\t" + std::to_string(profit) + '$';

    grain(&gshader);
    DrawRectangle(320 / 3 * 2, 0, 320 / 2, 240, profit > 0 ? GREEN : RED);
    EndShaderMode();
    DrawText(money_txt.c_str(), 320 / 3 * 2 + 10, 20, 16, BLACK);
    DrawText(profit_txt.c_str(), 320 / 3 * 2 + 10, 60, 16, BLACK);
    DrawText(shares_txt.c_str(), 320 / 3 * 2 + 10, 100, 16, BLACK);

    for (int i = 0; i < 3; i++) {
      DrawText(input_hints[i], 320 / 3 * 2 + 5, 140 + i * 14, 12, BLACK);
    };

    for (int i = 0; i < 10; i++) {
      if (i > 0)
        DrawLineEx({getStockX(i - 1) + 5,
                    getStockY(prevShareValue[i - 1], prevShareValue) + 5},
                   {getStockX(i) + 5,
                    getStockY(prevShareValue[i], prevShareValue) + 5},
                   2, prevShareValue[i] > prevShareValue[i - 1] ? GREEN : RED);
    }
    for (int i = 0; i < 10; i++) {
      DrawRectangle(getStockX(i), getStockY(prevShareValue[i], prevShareValue),
                    12, 12, GREEN);
      DrawText(std::to_string(prevShareValue[i]).c_str(),
               getStockX(i) + 6 -
                   MeasureText(std::to_string(prevShareValue[i]).c_str(), 12) /
                       2.0f,
               getStockY(prevShareValue[i], prevShareValue), 12, BLACK);
    }

    EndTextureMode();

    BeginDrawing();
    DrawRenderTexture(target, 320, 240);
    DrawFPS(0, 0);
    EndDrawing();
  }

  StopMusicStream(music);
  UnloadMusicStream(music);
  UnloadRenderTexture(target);
  CloseAudioDevice();

  CloseWindow();
  return 0;
}
