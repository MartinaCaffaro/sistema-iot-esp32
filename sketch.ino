// Sistema IoT: ESP32 + DHT22 + LDR + LED -> ThingSpeak
#include <WiFi.h>
#include <ThingSpeak.h>
#include <DHT.h>

// --- Credenciales (valores de ejemplo, no publicar las reales) ---
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";
unsigned long CHANNEL_ID = 0;
const char* WRITE_API_KEY = "TU_WRITE_API_KEY";

// --- Pines ---
#define PIN_DHT 4
#define PIN_LDR 34
#define PIN_LED 26

// --- Parámetros ---
const float TEMP_LIMITE = 28.0;
const unsigned long INTERVALO_LECTURA = 2000;
const unsigned long INTERVALO_ENVIO   = 30000;

DHT dht(PIN_DHT, DHT22);
WiFiClient client;

unsigned long tLectura = 0;
unsigned long tEnvio   = 0;
float temp = NAN;
float hum  = NAN;
int   luz  = 0;
bool  ledEncendido = false;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  dht.begin();

  Serial.print("Conectando a WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" Conectado!");
  ThingSpeak.begin(client);
}

void leerSensores() {
  temp = dht.readTemperature();
  hum  = dht.readHumidity();
  luz  = map(analogRead(PIN_LDR), 0, 4095, 0, 100);
}

void controlarActuador() {
  // LED encendido si la temperatura supera el límite
  if (!isnan(temp)) {
    ledEncendido = (temp > TEMP_LIMITE);
    digitalWrite(PIN_LED, ledEncendido ? HIGH : LOW);
  }
}

void enviarThingSpeak() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    Serial.println("Sin WiFi, reintentando...");
    return;
  }
  if (isnan(temp) || isnan(hum)) {
    Serial.println("Lectura DHT22 inválida");
    return;
  }
  ThingSpeak.setField(1, temp);
  ThingSpeak.setField(2, hum);
  ThingSpeak.setField(3, luz);
  ThingSpeak.setField(4, ledEncendido ? 1 : 0);

  int codigo = ThingSpeak.writeFields(CHANNEL_ID, WRITE_API_KEY);
  if (codigo == 200) Serial.println("Enviado OK");
  else Serial.println("Error al enviar: " + String(codigo));
}

void loop() {
  unsigned long ahora = millis();

  if (ahora - tLectura >= INTERVALO_LECTURA) {
    tLectura = ahora;
    leerSensores();
    controlarActuador();
    Serial.printf("T=%.1fC  H=%.1f%%  Luz=%d%%  LED=%s\n",
                  temp, hum, luz, ledEncendido ? "ON" : "OFF");
  }

  if (ahora - tEnvio >= INTERVALO_ENVIO) {
    tEnvio = ahora;
    enviarThingSpeak();
  }
}
