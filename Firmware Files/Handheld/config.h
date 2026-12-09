#pragma once
#include <Arduino.h>

//  the file to edit if changing wires later (for breadboard builds)
#define DEBUG_SERIAL 1

#if DEBUG_SERIAL
  #define LOG(x)    Serial.print(x)
  #define LOGLN(x)  Serial.println(x)
  #define LOGF(...) Serial.printf(__VA_ARGS__)
#else
  #define LOG(x)    do {} while (0)
  #define LOGLN(x)  do {} while (0)
  #define LOGF(...) do {} while (0)
#endif

#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))


namespace Pin {
  constexpr uint8_t Up     = 0;    
  constexpr uint8_t Down   = 1;    
  constexpr uint8_t Left   = 3;    
  constexpr uint8_t Right  = 4;    
  constexpr uint8_t BtnA   = 5;    
  constexpr uint8_t BtnB   = 10;  

  constexpr uint8_t Sda    = 6;  
  constexpr uint8_t Scl    = 7;   

  constexpr uint8_t Buzzer = 21;   
}

// Display
constexpr uint8_t  SCREEN_W  = 128;
constexpr uint8_t  SCREEN_H  = 64;
constexpr uint8_t  OLED_ADDR = 0x3C;     
constexpr uint32_t I2C_HZ    = 400000;   

// ---------- Buttons ----------
constexpr uint8_t  DEBOUNCE_MS  = 12;   
constexpr uint16_t EXIT_HOLD_MS = 5000;  //i put 5 seconds hold to quit game for now, might hcange later

// ---------- Games ----------
constexpr uint8_t GAME_COUNT = 5;
