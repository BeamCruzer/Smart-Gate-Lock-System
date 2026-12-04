#include "LocalConfig.h"
#define BLYNK_TEMPLATE_ID GATE_BLYNK_TEMPLATE_ID
#define BLYNK_TEMPLATE_NAME GATE_BLYNK_TEMPLATE_NAME
#define BLYNK_FIRMWARE_VERSION "1.0.1"

#include <SPI.h>
#include <LoRa.h>

#define LORA_SS    D8
#define LORA_RST   D3
#define LORA_DIO0  D1

int actionStep = 0;           // sequence step tracker
unsigned long stepStart = 0;  // timestamp for step timing

//V1 Fully unlock
//V0 Partial unlock
#define lock D2
#define camera D0

#define BLYNK_PRINT Serial
//#define BLYNK_DEBUG

#define APP_DEBUG

// Uncomment your board, or configure a custom board in Settings.h
//#define USE_SPARKFUN_BLYNK_BOARD
#define USE_NODE_MCU_BOARD
//#define USE_WITTY_CLOUD_BOARD
//#define USE_WEMOS_D1_MINI

#include "BlynkEdgent.h"

BLYNK_WRITE(V1)                                             //Unlock
{
  if (param.asInt() == 1) {
    unlock();
  }
}

void setup()
{
  pinMode(lock, OUTPUT);
  pinMode(camera, OUTPUT);
  digitalWrite(lock, LOW);
  digitalWrite(camera, LOW);
  Serial.begin(115200);

  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  if (!LoRa.begin(433E6)) 
  {
    Serial.println("LoRa init failed. Check your connections.");
    while (true);
  }

  Serial.println("LoRa Receiver ready");
  BlynkEdgent.begin();
}

void loop() 
{
  BlynkEdgent.run();
  LoRaReceiver();
}