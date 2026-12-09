#pragma once
#include <stdio.h>
#include <math.h>
#include "gfx.h"
#include "input.h"
#include "sound.h"

//the common things for every game
constexpr int HUD_H   = 8;
constexpr int FIELD_Y = HUD_H;
constexpr int FIELD_H = SCREEN_H - HUD_H;    


static const NoteStep SFX_GAMEOVER[] = { {Hz::G5, 110}, {Hz::E5, 110}, {Hz::C5, 110}, {Hz::G4, 380} };
static const NoteStep SFX_NEWBEST[]  = { {Hz::C5, 90}, {Hz::E5, 90}, {Hz::G5, 90}, {Hz::C6, 120},
                                         {0, 40}, {Hz::G5, 80}, {Hz::C6, 320} };


static void drawSprite(int x, int y, const char* const* rows, int h,
                       uint16_t color = SH110X_WHITE) {
  for (int r = 0; r < h; r++) {
    const char* row = rows[r];
    for (int c = 0; row[c]; c++) {
      if (row[c] == '#') display.drawPixel(x + c, y + r, color);
    }
  }
}

class Game {
public:
  virtual ~Game() {}
  virtual void reset() = 0;
  virtual bool update(uint32_t dtMs) = 0;
  virtual void draw() = 0;
  virtual int  score() const = 0;
  virtual void drawHudExtra() {}   
};
