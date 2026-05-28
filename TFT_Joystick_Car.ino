/*
Car Avoidance Game with Joystick
TFT LCD ST7735S
Analog Joystick

Wire Connection TFT + UNO
1. ST7735 Pin	Arduino Pin
VCC	        5V or 3.3V
GND	        GND
CS	        D10
RST	        D9
DC (A0)	D8
SDA (MOSI)	D11
SCK	        D13

2. Wiring for Analog Joystick + Arduino Uno
Joystick Pin	Arduino Uno Pin	Function
VCC	            5V	            Power supply
GND	            GND	            Ground
VRx	            A0	            Horizontal analog input
VRy	            A1	            Vertical analog input
SW	            D2 (optional)	Button (digital read)
*/


#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

// TFT Pins
#define TFT_CS     10
#define TFT_RST    9
#define TFT_DC     8

// Joystick Pins
#define JOY_X A0
#define JOY_Y A1

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

#define CAR_WIDTH  10
#define CAR_HEIGHT 15
#define ROAD_WIDTH 60
#define ROAD_LEFT  34  // center the road
#define ROAD_RIGHT (ROAD_LEFT + ROAD_WIDTH)

int carX, carY;
int obstacleX, obstacleY;
bool gameOver = false;
int gameOverCount = 0;
const int maxRestarts = 10;

void drawCar(int x, int y, uint16_t color) {
  tft.fillRect(x, y, CAR_WIDTH, CAR_HEIGHT, color);
}

void drawObstacle(int x, int y, uint16_t color) {
  tft.fillRect(x, y, CAR_WIDTH, CAR_HEIGHT, color);
}

void resetGame() {
  tft.fillScreen(ST77XX_BLACK);
  tft.drawRect(ROAD_LEFT - 2, 0, ROAD_WIDTH + 4, tft.height(), ST77XX_WHITE); // road edges
  carX = ROAD_LEFT + ROAD_WIDTH / 2 - CAR_WIDTH / 2;
  carY = tft.height() - CAR_HEIGHT - 5;
  obstacleX = ROAD_LEFT + random(0, ROAD_WIDTH - CAR_WIDTH);
  obstacleY = -CAR_HEIGHT;
  gameOver = false;
}

void showGameOverScreen() {
  tft.setTextColor(ST77XX_RED);
  tft.setTextSize(2);
  tft.setCursor(20, 60);
  tft.print("Game Over");
  delay(1500);
  gameOverCount++;

  if (gameOverCount < maxRestarts) {
    resetGame();
  } else {
    tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(5, 40);
    tft.setTextColor(ST77XX_YELLOW);
    tft.setTextSize(1);
    tft.print("Game Over Limit");
    tft.setCursor(30, 60);
    tft.print("Reached");
    while (1);  // halt game forever
  }
}

void setup() {
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  randomSeed(analogRead(A2));
  resetGame();
}

void loop() {
  if (gameOver) {
    showGameOverScreen();
    return;
  }

  // Clear previous car and obstacle
  drawCar(carX, carY, ST77XX_BLACK);
  drawObstacle(obstacleX, obstacleY, ST77XX_BLACK);

  // Read joystick
  int xVal = analogRead(JOY_X);
  if (xVal < 400 && carX > ROAD_LEFT) {
    carX -= 4;
  } else if (xVal > 600 && carX < ROAD_RIGHT - CAR_WIDTH) {
    carX += 4;
  }

  // Move obstacle
  obstacleY += 4;

  // Respawn obstacle
  if (obstacleY > tft.height()) {
    obstacleY = -CAR_HEIGHT;
    obstacleX = ROAD_LEFT + random(0, ROAD_WIDTH - CAR_WIDTH);
  }

  // Collision detection
  if (carX < obstacleX + CAR_WIDTH &&
      carX + CAR_WIDTH > obstacleX &&
      carY < obstacleY + CAR_HEIGHT &&
      carY + CAR_HEIGHT > obstacleY) {
    gameOver = true;
  }

  // Draw updated positions
  drawCar(carX, carY, ST77XX_BLUE);
  drawObstacle(obstacleX, obstacleY, ST77XX_RED);

  delay(80); // control game speed
}
