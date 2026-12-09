#pragma once
#include "gamebase.h"
#the brickbreaker game

static const NoteStep SFX_BRK_LOST[]  = { {300, 100}, {220, 120}, {140, 200} };
static const NoteStep SFX_BRK_LEVEL[] = { {Hz::C5, 70}, {Hz::E5, 70}, {Hz::G5, 70}, {Hz::C6, 160} };

class BreakoutGame : public Game {
public:
  void reset() override {
    score_ = 0;
    lives_ = 3;
    level_ = 1;
    dead_ = false;
    padX_ = (SCREEN_W - PAD_W) / 2.0f;
    fillBricks();
    launched_ = false;
  }

  bool update(uint32_t dtMs) override {
    const float dt = dtMs / 1000.0f;

    int dir = 0;
    if (input.held(BTN_LEFT))  dir -= 1;
    if (input.held(BTN_RIGHT)) dir += 1;
    padX_ += dir * PAD_SPEED * dt;
    if (padX_ < 0) padX_ = 0;
    if (padX_ > SCREEN_W - PAD_W) padX_ = SCREEN_W - PAD_W;

    if (!launched_) {
      ballX_ = padX_ + PAD_W / 2.0f - 1.5f;
      ballY_ = PAD_Y - 4.0f;
      if (input.pressed(BTN_A)) {
        launched_ = true;
        const float a = random(-30, 31) * 0.0174533f;
        vx_ = speed() * sinf(a);
        vy_ = -speed() * cosf(a);
        sound.beep(700, 30);
      }
      return dead_;
    }

    const float sp = sqrtf(vx_ * vx_ + vy_ * vy_);
    int n = (int)ceilf(sp * dt);
    if (n < 1) n = 1;
    const float sdt = dt / n;
    for (int i = 0; i < n && launched_; i++) stepBall(sdt);

    if (!dead_ && bricksLeft_ == 0) nextLevel();
    return dead_;
  }

  void draw() override {
    for (int r = 0; r < BR_ROWS; r++)
      for (int c = 0; c < BR_COLS; c++)
        if (bricks_[r][c])
          display.fillRect(BR_X0 + c * BR_PX, BR_Y0 + r * BR_PY, BR_W, BR_H, SH110X_WHITE);

    display.fillRect((int)padX_, PAD_Y, PAD_W, PAD_H, SH110X_WHITE);
    display.fillRect((int)ballX_, (int)ballY_, 3, 3, SH110X_WHITE);

    if (!launched_ && (millis() / 400) % 2 == 0) {
      display.setTextColor(SH110X_WHITE);
      printCentered("A: LAUNCH", 40, 1);
    }
  }

  void drawHudExtra() override {
    for (int i = 0; i < lives_; i++) display.fillRect(52 + i * 7, 2, 4, 4, SH110X_WHITE);
  }

  int score() const override { return score_; }

private:
  static constexpr int   BR_ROWS = 5, BR_COLS = 8;
  static constexpr int   BR_W = 14, BR_H = 4, BR_PX = 16, BR_PY = 5, BR_X0 = 1, BR_Y0 = 12;
  static constexpr int   PAD_W = 22, PAD_H = 3, PAD_Y = 59;
  static constexpr float PAD_SPEED = 120.0f;

  bool  bricks_[BR_ROWS][BR_COLS];
  int   bricksLeft_ = 0;
  float padX_ = 0, ballX_ = 0, ballY_ = 0, vx_
