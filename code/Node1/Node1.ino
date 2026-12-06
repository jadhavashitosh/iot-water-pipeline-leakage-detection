#include <SPI.h>
#include <LoRa.h>

// Flow Sensor
#define FLOW_PIN 32

// LoRa Pins
#define SS 5
#define RST 14
#define DIO0 2

volatile int pulseCount = 0;
float flowRate = 0;

void IRAM_ATTR pulseCounter()
{
  pulseCount++;
}

void setup()
{
  Serial.begin(115200);

  pinMode(FLOW_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(FLOW_PIN), pulseCounter, RISING);

  // LoRa setup
  SPI.begin(18,19,23,5);
  LoRa.setPins(SS, RST, DIO0);

  if (!LoRa.begin(433E6))
  {
    Serial.println("LoRa init failed");
    while (1);
  }

  Serial.println("Node 2 (Flow Only) Started");
}

void loop()
{
  pulseCount = 0;
  delay(1000);   // measure for 1 second

  flowRate = pulseCount / 7.5;   // L/min

  // Send data
  LoRa.beginPacket();
  LoRa.print("N1");     // Node ID
  LoRa.print(flowRate);
  LoRa.endPacket();

  // Serial debug
  Serial.print("Flow: ");
  Serial.print(flowRate);
  Serial.println(" L/min");

  delay(1000);
}
