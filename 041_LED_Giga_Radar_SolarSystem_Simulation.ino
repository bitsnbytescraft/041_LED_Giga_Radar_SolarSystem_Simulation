#include <FastLED.h>

#define LED_PIN     2       // Pin 2 for LED data
#define NUM_LEDS    241     // Number of LEDs
#define LED_TYPE    WS2812B // Change to your LED type
#define COLOR_ORDER GRB     // Color order for WS2812B

CRGB leds[NUM_LEDS];

unsigned short daysPerYear[8];
unsigned short actualDay[8];

enum ePlanets {
  eMerkur,
  eVenus,
  eEarth,
  eMars,
  eJupiter,
  eSaturn,
  eUranus,
  eNeptun
};

void setup()
{
  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(70); // Set brightness (0-255)

  daysPerYear[eMerkur] = 88;
  daysPerYear[eVenus] = 225;
  daysPerYear[eEarth] = 365;
  daysPerYear[eMars] = 687;
  daysPerYear[eJupiter] = 4333;
  daysPerYear[eSaturn] = 10759;
  daysPerYear[eUranus] = 30687;
  daysPerYear[eNeptun] = 60190;

  actualDay[eMerkur] = 0;
  actualDay[eVenus] = 0;
  actualDay[eEarth] = 0;
  actualDay[eMars] = 0;
  actualDay[eJupiter] = 0;
  actualDay[eSaturn] = 0;
  actualDay[eUranus] = 0;
  actualDay[eNeptun] = 0;
}

void loop()
{
  int ringOffsets[] = {0, 60, 108, 148, 180, 204, 220, 232, 240}; // Starting indices for each ring
  int ringSizes[] = {60, 48, 40, 32, 24, 16, 12, 8, 1};  // Circumference of each ring

  FastLED.clear();

  leds[getPixelOnCircle(60, (int)map(actualDay[eNeptun], 0, daysPerYear[eNeptun], 359, 0))] = CHSV(160, 255, 255);        // Ring 1
  leds[60 + getPixelOnCircle(48, (int)map(actualDay[eUranus], 0, daysPerYear[eUranus], 359, 0))] = CHSV(200, 255, 255);   // Ring 2
  leds[108 + getPixelOnCircle(40, (int)map(actualDay[eSaturn], 0, daysPerYear[eSaturn], 359, 0))] = CHSV(20, 255, 255);   // Ring 3
  leds[148 + getPixelOnCircle(32, (int)map(actualDay[eJupiter], 0, daysPerYear[eJupiter], 359, 0))] = CHSV(32, 255, 255); // Ring 4
  leds[180 + getPixelOnCircle(24, (int)map(actualDay[eMars], 0, daysPerYear[eMars], 359, 0))] = CHSV(8, 255, 255);        // Ring 5
  leds[204 + getPixelOnCircle(16, (int)map(actualDay[eEarth], 0, daysPerYear[eEarth], 359, 0))] = CHSV(130, 255, 255);    // Ring 6
  leds[220 + getPixelOnCircle(12, (int)map(actualDay[eVenus], 0, daysPerYear[eVenus], 359, 0))] = CHSV(45, 255, 100);     // Ring 7
  leds[232 + getPixelOnCircle(8, (int)map(actualDay[eMerkur], 0, daysPerYear[eMerkur], 359, 0))] = CHSV(30, 20, 100);     // Ring 8
  leds[240 + getPixelOnCircle(1, 0)] = CRGB::Yellow;                                                                      // Ring 9

  FastLED.show();

  passPlanetDay(&daysPerYear[eNeptun], &actualDay[eNeptun]);
  passPlanetDay(&daysPerYear[eUranus], &actualDay[eUranus]);
  passPlanetDay(&daysPerYear[eSaturn], &actualDay[eSaturn]);
  passPlanetDay(&daysPerYear[eJupiter], &actualDay[eJupiter]);
  passPlanetDay(&daysPerYear[eMars], &actualDay[eMars]);
  passPlanetDay(&daysPerYear[eEarth], &actualDay[eEarth]);
  passPlanetDay(&daysPerYear[eVenus], &actualDay[eVenus]);
  passPlanetDay(&daysPerYear[eMerkur], &actualDay[eMerkur]);

  delay(2);
}

void passPlanetDay(unsigned short* pDaysPerYear, unsigned short* pActualDay)
{
  (*pActualDay) += 2;

  if (*pActualDay >= *pDaysPerYear)
  {
    *pActualDay = 0;
  }
}

int getPixelOnCircle(int circumference, int angle)
{
  return (angle * circumference) / 360;
}