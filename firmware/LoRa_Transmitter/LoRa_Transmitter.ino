#include <SPI.h>
#include <LoRa.h>
#include "LocalConfig.h"

#define LORA_SS    D8
#define LORA_RST   D0
#define LORA_DIO0  D2

#define BUTTON_PIN D1
#define LED_PIN    LED_BUILTIN

#define ACK_TIMEOUT 1000  // Wait 1 second for ACK
#define DEBOUNCE_DELAY 50 // Debounce time in milliseconds

unsigned long lastSendTime = 0;
unsigned long lastDebounceTime = 0;
bool waitingAck = false;
int buttonState = LOW;      // Current reading from the input pin
int lastButtonState = LOW;  // Previous reading from the input pin


void setup() 
{
  pinMode(BUTTON_PIN, INPUT);  // Assuming external pulldown resistor; button press pulls pin HIGH
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);  // LED OFF
  Serial.begin(115200);

  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  if (!LoRa.begin(433E6)) 
  {
    Serial.println("LoRa init failed. Check your connections.");
    while (true);
  }
  Serial.println("LoRa Transmitter ready");
}


void loop() 
{
  // Read the button state with debounce
  int reading = digitalRead(BUTTON_PIN);

  // If the switch changed, due to noise or pressing:
  if (reading != lastButtonState) 
  {
    // Reset the debouncing timer
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) 
  {
    // Whatever the reading is at, it's been there for longer than the debounce
    // delay, so take it as the actual current state:
    if (reading != buttonState) 
    {
      buttonState = reading;

      // Only trigger send if the new button state is HIGH (pressed in pulldown mode)
      if (buttonState == HIGH && !waitingAck) 
      {
        Serial.println("Button pressed, sending message...");
        LoRa.beginPacket();
        LoRa.print(GATE_LORA_COMMAND);
        LoRa.endPacket();
        waitingAck = true;
        lastSendTime = millis();  // Record the time of sending
      }
    }
  }

  // Save the reading for next time through the loop
  lastButtonState = reading;

  if (waitingAck) 
  {
    // Check for timeout
    if (millis() - lastSendTime > ACK_TIMEOUT) 
    {
      Serial.println("ACK timeout: No response from receiver.");
      waitingAck = false;
      return;  // Exit to allow new button presses
    }

    // Check for incoming packet
    int packetSize = LoRa.parsePacket();
    if (packetSize) 
    {
      String ack = "";
      while (LoRa.available()) 
      {
        ack += (char)LoRa.read();
      }

      if (ack == "ACK") 
      {
        Serial.println("Acknowledgement Received!");
        blinkTwice();
        waitingAck = false;
      }
    }
  }
}


void blinkTwice() 
{
  for (int i = 0; i < 2; i++) 
  {
    digitalWrite(LED_PIN, LOW);   // LED ON for ESP8266 (active low)
    delay(200);
    digitalWrite(LED_PIN, HIGH);  // LED OFF
    delay(200);
  }
}