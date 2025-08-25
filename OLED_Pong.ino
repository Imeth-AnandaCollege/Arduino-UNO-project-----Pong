/*
  Mini Pong (single paddle) on SSD1306 I2C OLED
  Buttons: D2 left, D3 right (to GND, INPUT_PULLUP)
*/
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int BTN_LEFT  = 2;
const int BTN_RIGHT = 3;

int paddleX = 54;
int paddleWidth = 20;
int paddleHeight = 4;

int ballX = 64;
int ballY = 32;
int ballDX = 2;
int ballDY = 2;

int score = 0;

void setup() {
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { for(;;); }
  display.clearDisplay();
}

void loop() {
  if (digitalRead(BTN_LEFT) == LOW)  paddleX -= 3;
  if (digitalRead(BTN_RIGHT) == LOW) paddleX += 3;
  paddleX = constrain(paddleX, 0, SCREEN_WIDTH - paddleWidth);

  ballX += ballDX;
  ballY += ballDY;

  if (ballX <= 0 || ballX >= SCREEN_WIDTH - 2) ballDX = -ballDX;
  if (ballY <= 0) ballDY = -ballDY;

  if (ballY >= SCREEN_HEIGHT - paddleHeight - 2) {
    if (ballX + 2 >= paddleX && ballX <= paddleX + paddleWidth) {
      ballDY = -ballDY;
      score++;
    } else {
      display.clearDisplay();
      display.setTextSize(2);
      display.setTextColor(SSD1306_WHITE);
      display.setCursor(15, 20);
      display.print("Game Over");
      display.setCursor(30, 50);
      display.setTextSize(1);
      display.print("Score: ");
      display.print(score);
      display.display();
      delay(3000);
      ballX = 64; ballY = 32; ballDX = 2; ballDY = 2; paddleX = 54; score = 0;
    }
  }

  display.clearDisplay();
  display.fillRect(paddleX, SCREEN_HEIGHT - paddleHeight, paddleWidth, paddleHeight, SSD1306_WHITE);
  display.fillRect(ballX, ballY, 2, 2, SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Score: "); display.print(score);
  display.display();
  delay(30);
}
