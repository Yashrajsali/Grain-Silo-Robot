#define BLYNK_TEMPLATE_ID "TMPL3OVSJLGHm"
#define BLYNK_TEMPLATE_NAME "grain"
#define BLYNK_AUTH_TOKEN "PEupnuDR6FQM0U1R-L2WBrkzSnbX5qFQ"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// WiFi credentials
char ssid[] = "Ishan";
char pass[] = "33333333";

// ---------------- DHT SETUP ----------------
#define DHTPIN 26
#define DHTTYPE DHT11   // Change to DHT22 if needed

DHT dht(DHTPIN, DHTTYPE);

// ---------------- MOTOR PINS ----------------
#define M11 15
#define M12 2
#define M13 4
#define M14 16
#define M21 17
#define M22 5
#define M23 18
#define M24 19

BlynkTimer timer;

// Function to set motor outputs
void setMotorOutputs(
  bool m11, bool m12, bool m13, bool m14, 
  bool m21, bool m22, bool m23, bool m24
) {
  digitalWrite(M11, m11 ? HIGH : LOW);
  digitalWrite(M12, m12 ? HIGH : LOW);
  digitalWrite(M13, m13 ? HIGH : LOW);
  digitalWrite(M14, m14 ? HIGH : LOW);
  digitalWrite(M21, m21 ? HIGH : LOW);
  digitalWrite(M22, m22 ? HIGH : LOW);
  digitalWrite(M23, m23 ? HIGH : LOW);
  digitalWrite(M24, m24 ? HIGH : LOW);
}

// ---------------- DHT FUNCTION ----------------
void sendDHTData() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    Serial.println("Failed to read from DHT!");
    return;
  }

  Serial.print("Temp: ");
  Serial.print(temp);
  Serial.print(" °C  Humidity: ");
  Serial.println(hum);

  Blynk.virtualWrite(V6, temp);
  Blynk.virtualWrite(V7, hum);
}

// ---------------- BLYNK CONTROLS ----------------
BLYNK_WRITE(V0) { 
  if (param.asInt() == 1) {
    setMotorOutputs(LOW,HIGH,LOW,HIGH, HIGH,LOW,HIGH,LOW);
  } else setMotorOutputs(LOW,LOW,LOW,LOW,LOW,LOW,LOW,LOW);
}

BLYNK_WRITE(V1) { 
  if (param.asInt() == 1) {
    setMotorOutputs(HIGH,LOW,HIGH,LOW, LOW,HIGH,LOW,HIGH);
  } else setMotorOutputs(LOW,LOW,LOW,LOW,LOW,LOW,LOW,LOW);
}

BLYNK_WRITE(V2) { 
  if (param.asInt() == 1) {
    setMotorOutputs(HIGH,LOW,LOW,HIGH, HIGH,LOW,LOW,HIGH);
  } else setMotorOutputs(LOW,LOW,LOW,LOW,LOW,LOW,LOW,LOW);
}

BLYNK_WRITE(V3) {
  if (param.asInt() == 1) {
    setMotorOutputs(LOW,HIGH,HIGH,LOW, LOW,HIGH,HIGH,LOW);
  } else setMotorOutputs(LOW,LOW,LOW,LOW,LOW,LOW,LOW,LOW);
}

BLYNK_WRITE(V4) { 
  if (param.asInt() == 1) {
    setMotorOutputs(HIGH,LOW,HIGH,LOW, HIGH,LOW,HIGH,LOW);
  } else setMotorOutputs(LOW,LOW,LOW,LOW,LOW,LOW,LOW,LOW);
}

BLYNK_WRITE(V5) { 
  if (param.asInt() == 1) {
    setMotorOutputs(LOW,HIGH,LOW,HIGH, LOW,HIGH,LOW,HIGH);
  } else setMotorOutputs(LOW,LOW,LOW,LOW,LOW,LOW,LOW,LOW);
}

// ---------------- SETUP ----------------
void setup() {

  pinMode(M11, OUTPUT);
  pinMode(M12, OUTPUT);
  pinMode(M13, OUTPUT);
  pinMode(M14, OUTPUT);
  pinMode(M21, OUTPUT);
  pinMode(M22, OUTPUT);
  pinMode(M23, OUTPUT);
  pinMode(M24, OUTPUT);

  setMotorOutputs(LOW,LOW,LOW,LOW,LOW,LOW,LOW,LOW);

  Serial.begin(115200);

  dht.begin();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, "blynk.cloud", 80);

  // Read DHT every 2 seconds
  timer.setInterval(2000L, sendDHTData);

  Serial.println("System Ready!");
}

// ---------------- LOOP ----------------
void loop() {
  Blynk.run();
  timer.run();
}
