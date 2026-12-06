
#include <WiFi.h>
#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <Adafruit_BMP280.h>

#define FLOW_PIN 32
#define RELAY_PIN 13
#define BUZZER 27

#define SS 5
#define RST 14
#define DIO0 2

Adafruit_BMP280 bmp;

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

WiFiServer server(80);

volatile int pulseCount = 0;

float flowCentral = 0;
float flowNode1 = 0;

float pressureCentral = 0;
float pressureNode1 = 0;

bool bmpOK = false;
bool leak = false;

float pipeLength = 10.0;
float distance = 0;

unsigned long previousMillis = 0;

void IRAM_ATTR pulseCounter()
{
  pulseCount++;
}

void setup()
{
  Serial.begin(115200);

  pinMode(FLOW_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // Active LOW relay: initially OFF
  digitalWrite(RELAY_PIN, HIGH);
  digitalWrite(BUZZER, LOW);

  attachInterrupt(
    digitalPinToInterrupt(FLOW_PIN),
    pulseCounter,
    RISING
  );

  // BMP280 initialization
  Wire.begin(21, 22);

  if (bmp.begin(0x76))
  {
    bmpOK = true;
    Serial.println("BMP280 detected at 0x76");
  }
  else if (bmp.begin(0x77))
  {
    bmpOK = true;
    Serial.println("BMP280 detected at 0x77");
  }
  else
  {
    Serial.println("BMP280 not detected");
  }

  // LoRa initialization
  SPI.begin(18, 19, 23, 5);

  LoRa.setPins(SS, RST, DIO0);

  if (!LoRa.begin(433E6))
  {
    Serial.println("LoRa initialization failed!");
    while (1);
  }

  LoRa.setSyncWord(0xF3);

  Serial.println("LoRa Receiver Ready");

  // WiFi initialization
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.begin();

  Serial.println("Web Server Started");
}

void loop()
{
  // Calculate flow every 1 second
  if (millis() - previousMillis >= 1000)
  {
    previousMillis = millis();

    noInterrupts();
    int pulses = pulseCount;
    pulseCount = 0;
    interrupts();

    flowCentral = pulses / 7.5;

    if (bmpOK)
    {
      pressureCentral = bmp.readPressure() / 100.0;
    }
    else
    {
      pressureCentral = NAN;
    }

    Serial.println("\n------ CENTRAL NODE ------");

    Serial.print("Flow: ");
    Serial.print(flowCentral);
    Serial.println(" L/min");

    Serial.print("Pressure: ");
    Serial.print(pressureCentral);
    Serial.println(" hPa");
  }

  // Receive Node 1 data through LoRa
  int packetSize = LoRa.parsePacket();

  if (packetSize)
  {
    String data = "";

    while (LoRa.available())
    {
      data += (char)LoRa.read();
    }

    int comma = data.indexOf(',');

    if (comma > 0)
    {
      flowNode1 = data.substring(0, comma).toFloat();
      pressureNode1 = data.substring(comma + 1).toFloat();

      Serial.println("\n------ NODE 1 ------");

      Serial.print("Flow: ");
      Serial.print(flowNode1);
      Serial.println(" L/min");

      Serial.print("Pressure: ");
      Serial.print(pressureNode1);
      Serial.println(" hPa");

      Serial.print("RSSI: ");
      Serial.println(LoRa.packetRssi());
    }
  }

  // Leak detection
  float flowDifference = abs(flowCentral - flowNode1);

  if (flowDifference > 2.0)
  {
    leak = true;

    // Approximate distance estimate
    if (flowCentral > 0)
    {
      distance =
        (flowDifference / flowCentral) * pipeLength;

      distance = constrain(distance, 0, pipeLength);
    }

    // Active LOW relay
    digitalWrite(RELAY_PIN, LOW);

    digitalWrite(BUZZER, HIGH);

    Serial.println("!!! LEAK DETECTED !!!");

    Serial.print("Approximate Distance: ");
    Serial.print(distance);
    Serial.println(" meters");
  }
  else
  {
    leak = false;
    distance = 0;

    digitalWrite(RELAY_PIN, HIGH);
    digitalWrite(BUZZER, LOW);
  }

  // Web server
  WiFiClient client = server.available();

  if (client)
  {
    unsigned long timeout = millis();

    while (client.connected() &&
           !client.available() &&
           millis() - timeout < 1000)
    {
      delay(1);
    }

    if (client.available())
    {
      client.readStringUntil('\r');

      client.println("HTTP/1.1 200 OK");
      client.println("Content-type:text/html");
      client.println("Connection: close");
      client.println();

      client.println("<!DOCTYPE html>");
      client.println("<html>");
      client.println("<head>");

      client.println("<meta http-equiv='refresh' content='2'>");

      client.println("<meta name='viewport' content='width=device-width, initial-scale=1'>");

      client.println("<style>");

      client.println("body{font-family:Arial;background:#eef2f3;text-align:center;margin:20px;}");

      client.println("h1{color:#003366;}");

      client.println("table{margin:auto;border-collapse:collapse;width:90%;max-width:700px;background:white;}");

      client.println("th,td{border:1px solid #ddd;padding:14px;font-size:17px;}");

      client.println("th{background:#003366;color:white;}");

      client.println(".pipe{height:30px;width:90%;max-width:600px;margin:30px auto;border-radius:20px;position:relative;overflow:hidden;}");

      client.println(".normal{background:#16a34a;}");

      client.println(".danger{background:red;animation:blink 0.7s infinite;}");

      client.println("@keyframes blink{50%{opacity:0.3;}}");

      client.println(".water{height:100%;width:200%;background:repeating-linear-gradient(90deg,#60d5ff 0px,#60d5ff 20px,#1685d5 20px,#1685d5 40px);animation:flow 2s linear infinite;}");

      client.println("@keyframes flow{from{transform:translateX(0);}to{transform:translateX(-40px);}}");

      client.println(".status{font-size:24px;font-weight:bold;}");

      client.println("</style>");
      client.println("</head>");
      client.println("<body>");

      client.println("<h1>Water Pipeline Leakage Detection Using IoT</h1>");

      client.println("<h3>Real-Time Monitoring Dashboard</h3>");

      client.println("<table>");

      client.println("<tr><th>Node</th><th>Flow Rate</th><th>Pressure</th></tr>");

      client.print("<tr><td>Central Node</td><td>");
      client.print(flowCentral, 2);
      client.print(" L/min</td><td>");

      if (bmpOK)
        client.print(pressureCentral, 2);
      else
        client.print("N/A");

      client.println(" hPa</td></tr>");

      client.print("<tr><td>Node 1</td><td>");
      client.print(flowNode1, 2);
      client.print(" L/min</td><td>");
      client.print(pressureNode1, 2);
      client.println(" hPa</td></tr>");

      client.println("</table>");

      client.println("<h2>Pipeline Monitoring</h2>");

      if (leak)
        client.println("<div class='pipe danger'><div class='water'></div></div>");
      else
        client.println("<div class='pipe normal'><div class='water'></div></div>");

      if (leak)
      {
        client.println("<div class='status' style='color:red'>LEAK DETECTED!</div>");

        client.print("<h3>Approximate Leak Distance: ");
        client.print(distance, 2);
        client.println(" meters from Central Node</h3>");

        client.println("<h3 style='color:red'>ALERT: Check Pipeline</h3>");
      }
      else
      {
        client.println("<div class='status' style='color:green'>SYSTEM NORMAL</div>");
        client.println("<h3>No Leak Detected</h3>");
      }

      client.println("<p>Pipeline Length: 10 meters</p>");

      client.println("<p>Relay Status: ");
      client.print(leak ? "Valve Control Activated" : "Normal");
      client.println("</p>");

      client.println("<p>Page updates every 2 seconds</p>");

      client.println("</body>");
      client.println("</html>");
    }

    delay(1);
    client.stop();
  }
}

