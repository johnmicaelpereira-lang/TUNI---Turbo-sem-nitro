#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

const char* WIFI_SSID     = "projetoIntegrador";
const char* WIFI_PASSWORD = "SENHA_DA_REDE";   // senha real não é publicada no GitHub

const char* MQTT_BROKER = "192.168.0.101";
const int   MQTT_PORT   = 1883;
const char* MQTT_TOPIC  = "dados_volante";

const int CAR_ID = 11;                // 0 = aceita qualquer car_id
const bool INVERTER_TRACAO  = true;   // mude para false se frente/ré ficar ao contrário
const bool INVERTER_DIRECAO = true;   // mude para false se esquerda/direita ficar ao contrário

// ====== AJUSTES ======
const float VOLANTE_VALOR_90   = 0.160f; // escala do sensor do volante em 90°
const float ZONA_MORTA_ACEL    = 0.05f;
const float ZONA_MORTA_VOLANTE = 0.35f;  // evita virar sozinho ao pisar no pedal
const int   PWM_MINIMO         = 60;     // 0-255
const float VELOCIDADE_MAX     = 1.0f;   // 0.0 a 1.0
const unsigned long TIMEOUT_MS = 500;    // sem comando = para

// ====== PINOS (L298N) ======
const int PIN_ENA = 5;   // tração (motor traseiro)
const int PIN_IN1 = 19;
const int PIN_IN2 = 18;

const int PIN_ENB = 23;  // direção (motor dianteiro)
const int PIN_IN3 = 21;
const int PIN_IN4 = 22;

// ====== PWM (core 2.x e 3.x) ======
#ifndef ESP_ARDUINO_VERSION_MAJOR
#define ESP_ARDUINO_VERSION_MAJOR 2
#endif
const int PWM_FREQ = 2000, PWM_RES = 8, PWM_CANAL = 0;

void pwmInit() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_ENA, PWM_FREQ, PWM_RES);
#else
  ledcSetup(PWM_CANAL, PWM_FREQ, PWM_RES);
  ledcAttachPin(PIN_ENA, PWM_CANAL);
#endif
}

void pwmEscreve(int duty) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(PIN_ENA, duty);
#else
  ledcWrite(PWM_CANAL, duty);
#endif
}

// ====== ESTADO ======
WiFiClient espClient;
PubSubClient mqtt(espClient);

float cmdVolante = 0, cmdAcelerador = 0;
bool  cmdHabilitado = false;
unsigned long ultimoComando = 0, ultimaTentativaMqtt = 0;

// ====== MOTORES ======
void pararTudo() {
  pwmEscreve(0);
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, LOW);
  digitalWrite(PIN_ENB, LOW);
  digitalWrite(PIN_IN3, LOW);
  digitalWrite(PIN_IN4, LOW);
}

void aplicarTracao(float a) {
  a = constrain(a, -VELOCIDADE_MAX, VELOCIDADE_MAX);
  if (INVERTER_TRACAO) a = -a;
  if (fabsf(a) < ZONA_MORTA_ACEL) {
    pwmEscreve(0);
    digitalWrite(PIN_IN1, LOW);
    digitalWrite(PIN_IN2, LOW);
    return;
  }
  digitalWrite(PIN_IN1, a > 0 ? HIGH : LOW);
  digitalWrite(PIN_IN2, a < 0 ? HIGH : LOW);
  int duty = PWM_MINIMO + (int)(fabsf(a) * (255 - PWM_MINIMO));
  pwmEscreve(constrain(duty, 0, 255));
}

void aplicarDirecao(float v) {
  if (INVERTER_DIRECAO) v = -v;
  if (v > ZONA_MORTA_VOLANTE) {
    digitalWrite(PIN_IN3, HIGH);
    digitalWrite(PIN_IN4, LOW);
    digitalWrite(PIN_ENB, HIGH);
  } else if (v < -ZONA_MORTA_VOLANTE) {
    digitalWrite(PIN_IN3, LOW);
    digitalWrite(PIN_IN4, HIGH);
    digitalWrite(PIN_ENB, HIGH);
  } else {
    digitalWrite(PIN_ENB, LOW);
    digitalWrite(PIN_IN3, LOW);
    digitalWrite(PIN_IN4, LOW);
  }
}

// ====== MQTT ======
void aoReceberMensagem(char* topico, byte* payload, unsigned int tamanho) {
  JsonDocument doc;
  if (deserializeJson(doc, payload, tamanho)) return;

  if (CAR_ID != 0 && !doc["car_id"].isNull() && doc["car_id"].as<int>() != CAR_ID) return;

  float volanteBruto = (float)(doc["volante"] | 0.0f);
  cmdVolante    = constrain(volanteBruto / VOLANTE_VALOR_90, -1.0f, 1.0f);
  cmdAcelerador = constrain((float)(doc["acelerador"] | 0.0f), -1.0f, 1.0f);

  JsonVariant h = doc["habilitado"];
  if (h.isNull()) cmdHabilitado = true;
  else cmdHabilitado = h.is<bool>() ? h.as<bool>() : (h.as<int>() != 0);

  ultimoComando = millis();
}

void conectarWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Conectando ao Wi-Fi");
  unsigned long inicio = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - inicio < 20000) {
    delay(300);
    Serial.print(".");
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Wi-Fi OK, IP: ");
    Serial.println(WiFi.localIP());
    WiFi.setSleep(false);        // desativa economia de energia do Wi-Fi (zera lag)
    espClient.setNoDelay(true);  // leitura imediata dos pacotes TCP/MQTT
  }
}

void garantirMqtt() {
  if (mqtt.connected()) return;
  if (WiFi.status() != WL_CONNECTED) return;
  if (millis() - ultimaTentativaMqtt < 3000) return;
  ultimaTentativaMqtt = millis();

  String id = "tuni-carro-" + String((uint32_t)esp_random(), HEX);
  Serial.print("Conectando ao MQTT... ");
  if (mqtt.connect(id.c_str())) {
    mqtt.subscribe(MQTT_TOPIC);
    Serial.println("OK");
  } else {
    Serial.print("falhou, rc=");
    Serial.println(mqtt.state());
  }
}

// ====== SETUP / LOOP ======
void setup() {
  Serial.begin(115200);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_ENB, OUTPUT);
  pinMode(PIN_IN3, OUTPUT);
  pinMode(PIN_IN4, OUTPUT);
  pwmInit();
  pararTudo();

  conectarWifi();
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  mqtt.setCallback(aoReceberMensagem);
  mqtt.setSocketTimeout(3);
}

void loop() {
  garantirMqtt();
  mqtt.loop();

  bool recente = (millis() - ultimoComando) < TIMEOUT_MS;
  if (cmdHabilitado && recente) {
    aplicarTracao(cmdAcelerador);
    aplicarDirecao(cmdVolante);
  } else {
    pararTudo();
  }
  delay(1);
}