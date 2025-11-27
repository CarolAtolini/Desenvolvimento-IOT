#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <NTPClient.h>
#include <WiFiUdp.h>

// CONFIGURAÇÕES DE REDE
const char* WIFI_SSID = "nome_wifi";
const char* WIFI_PASSWORD = "senha_wifi";
const char* MQTT_BROKER = "url_broker";
const char* MQTT_USER = "nome_user";
const char* MQTT_PASSWORD = "senha_user";

// CONSTANTES DO PROJETO
const int MQTT_PORT = 8883;
const char* DEVICE_ID = "smart_box_001";
const char* COMMAND_TOPIC = "iot_mobile/smart_box_001/commands";
const char* EVENT_TOPIC = "iot_mobile/smart_box_001/events";

// Certificado HiveMQ
const char* ca_cert = "-----BEGIN CERTIFICATE-----\n"
"MIIFazCCA1OgAwIBAgIRAIIQz7DSQONZRGPgu2OCiwAwDQYJKoZIhvcNAQELBQAw\n"
"TzELMAkGA1UEBhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2Vh\n"
"cmNoIEdyb3VwMRUwEwYDVQQDEwxJU1JHIFJvb3QgWDEwHhcNMTUwNjA0MTEwNDM4\n"
"WhcNMzUwNjA0MTEwNDM4WjBPMQswCQYDVQQGEwJVUzEpMCcGA1UEChMgSW50ZXJu\n"
"ZXQgU2VjdXJpdHkgUmVzZWFyY2ggR3JvdXAxFTATBgNVBAMTDElTUkcgUm9vdCBY\n"
"MTCCAiIwDQYJKoZIhvcNAQEBBQADggIPADCCAgoCggIBAK3oJHP0FDfzm54rVygc\n"
"h77ct984kIxuPOZXoHj3dcKi/vVqbvYATyjb3miGbESTtrFj/RQSa78f0uoxmyF+\n"
"0TM8ukj13Xnfs7j/EvEhmkvBioZxaUpmZmyPfjxwv60pIgbz5MDmgK7iS4+3mX6U\n"
"A5/TR5d8mUgjU+g4rk8Kb4Mu0UlXjIB0ttov0DiNewNwIRt18jA8+o+u3dpjq+sW\n"
"T8KOEUt+zwvo/7V3LvSye0rgTBIlDHCNAymg4VMk7BPZ7hm/ELNKjD+Jo2FR3qyH\n"
"B5T0Y3HsLuJvW5iB4YlcNHlsdu87kGJ55tukmi8mxdAQ4Q7e2RCOFvu396j3x+UC\n"
"B5iPNgiV5+I3lg02dZ77DnKxHZu8A/lJBdiB3QW0KtZB6awBdpUKD9jf1b0SHzUv\n"
"KBds0pjBqAlkd25HN7rOrFleaJ1/ctaJxQZBKT5ZPt0m9STJEadao0xAH0ahmbWn\n"
"OlFuhjuefXKnEgV4We0+UXgVCwOPjdAvBbI+e0ocS3MFEvzG6uBQE3xDk3SzynTn\n"
"jh8BCNAw1FtxNrQHusEwMFxIt4I7mKZ9YIqioymCzLq9gwQbooMDQaHWBfEbwrbw\n"
"qHyGO0aoSCqI3Haadr8faqU9GY/rOPNk3sgrDQoo//fb4hVC1CLQJ13hef4Y53CI\n"
"rU7m2Ys6xt0nUW7/vGT1M0NPAgMBAAGjQjBAMA4GA1UdDwEB/wQEAwIBBjAPBgNV\n"
"HRMBAf8EBTADAQH/MB0GA1UdDgQWBBR5tFnme7bl5AFzgAiIyBpY9umbbjANBgkq\n"
"hkiG9w0BAQsFAAOCAgEAVR9YqbyyqFDQDLHYGmkgJykIrGF1XIpu+ILlaS/V9lZL\n"
"ubhzEFnTIZd+50xx+7LSYK05qAvqFyFWhfFQDlnrzuBZ6brJFe+GnY+EgPbk6ZGQ\n"
"3BebYhtF8GaV0nxvwuo77x/Py9auJ/GpsMiu/X1+mvoiBOv/2X/qkSsisRcOj/KK\n"
"NFtY2PwByVS5uCbMiogziUwthDyC3+6WVwW6LLv3xLfHTjuCvjHIInNzktHCgKQ5\n"
"ORAzI4JMPJ+GslWYHb4phowim57iaztXOoJwTdwJx4nLCgdNbOhdjsnvzqvHu7Ur\n"
"TkXWStAmzOVyyghqpZXjFaH3pO3JLF+l+/+sKAIuvtd7u+Nxe5AW0wdeRlN8NwdC\n"
"jNPElpzVmbUq4JUagEiuTDkHzsxHpFKVK7q4+63SM1N95R1NbdWhscdCb+ZAJzVc\n"
"oyi3B43njTOQ5yOf+1CceWxG1bQVs5ZufpsMljq4Ui0/1lvh+wjChP4kqKOJ2qxq\n"
"4RgqsahDYVvTH9w7jXbyLeiNdd8XM2w9U/t7y0Ff/9yi0GE44Za4rF2LN9d11TPA\n"
"mRGunUHBcnWEvgJBQl9nJEiU0Zsnvgc/ubhPgXRR4Xq37Z0j4r7g1SgEEzwxA57d\n"
"emyPxgcYxn/eR44/KJ4EBs+lVDR3veyJm+kXQ99b21/+jh5Xos1AnX5iItreGCc=\n"
"-----END CERTIFICATE-----\n";

// PINOS
int reedSwitchPin = 14;
int ledPin = 4;
int buzzerPin = 5;
int buttonPin = 19;

// COISAS DE REDE
WiFiClientSecure wifiClient;
PubSubClient mqttClient(wifiClient);
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org");

// VARIAVEIS
unsigned long millisAgora;
unsigned long lastMsg = 0;
bool alarmIsActive = true;
bool alarmNeedsAck = false;
long alarmBaseTime = 0;
int alarmFreqHours = 0;
bool alarmIsRepeat = false;
long nextAlarmTime = 0;
unsigned long doseMissedTimer = 0;
bool doseMissedEventSent = false;
const long doseMissedDelay = 1000*10;

// DEBOUNCE
bool buttonStableState = LOW;
bool boxStableState = LOW;
bool lastButtonReading = LOW;
bool lastBoxReading = LOW;
unsigned long lastDebounceTimeButton = 0;
unsigned long lastDebounceTimeBox = 0;
const long debounceDelay = 50;

// BUZZER
unsigned long ativacaoBuzzer;
int duracaoBuzzer;
int intervaloBuzzer;
int quantidadeBuzzer = 0;
bool buzzerAtivo = false;

void apitarBuzzer(int duracao, int intervalo, int quantidade) {
  ativacaoBuzzer = millisAgora;
  duracaoBuzzer = duracao;
  intervaloBuzzer = intervalo;
  quantidadeBuzzer = quantidade;
}

void pararBuzzer() {
  Serial.println("Parando beeps do buzzer...");
  quantidadeBuzzer = 0;
  duracaoBuzzer = 0;
  digitalWrite(buzzerPin, LOW);
}

void verificarBuzzer() {
  if (quantidadeBuzzer == 0) {
    digitalWrite(buzzerPin, LOW);
    buzzerAtivo = false;
    return;
  }

  if (ativacaoBuzzer <= millisAgora) {
    if (millisAgora < ativacaoBuzzer + duracaoBuzzer) {
      digitalWrite(buzzerPin, HIGH);
      buzzerAtivo = true;
      return;
    }
  }
  //Desligar
  digitalWrite(buzzerPin, LOW);
  if (quantidadeBuzzer > 0 && buzzerAtivo) {
    ativacaoBuzzer = millisAgora + intervaloBuzzer;
    quantidadeBuzzer--;
  }
  buzzerAtivo = false;
}

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Conectando ao WiFi: ");
  Serial.println(WIFI_SSID);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi conectado!");
  Serial.print("Endereço IP: ");
  Serial.println(WiFi.localIP());
}

// Função para publicar eventos (Dispositivo -> App)
void publishEvent(String eventName) {
  StaticJsonDocument<64> doc; 
  doc["event"] = eventName;

  char buffer[64];
  serializeJson(doc, buffer);

  Serial.print("Publicando evento: ");
  Serial.println(buffer);
  mqttClient.publish(EVENT_TOPIC, buffer);
}

// Função para publicar o status do alarme (Dispositivo -> App)
void publishAlarmStatus(bool isActive) {
  if (isActive) {
    publishEvent("alarm_active");
  } else {
    publishEvent("alarm_inactive");
  }
}

// Função de Callback (App -> Dispositivo)
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Comando recebido [");
  Serial.print(topic);
  Serial.print("]: ");
  
  char message[length + 1];
  memcpy(message, payload, length);
  message[length] = '\0';
  Serial.println(message);

  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, message);

  if (error) {
    Serial.print("Falha ao ler JSON: ");
    Serial.println(error.c_str());
    return;
  }

  const char* command = doc["command"];
  
  if (strcmp(command, "set_schedule") == 0) {
    Serial.println("Recebido comando: set_schedule");
    
    alarmBaseTime = doc["value"]["time"].as<long long>() / 1000; 
    alarmIsRepeat = doc["value"]["repeat"].as<bool>();
    alarmFreqHours = doc["value"]["repeatFreq"].as<int>();

    // Calcula o próximo alarme
    timeClient.update();
    unsigned long long now = timeClient.getEpochTime();
    
    nextAlarmTime = alarmBaseTime;
    if(alarmIsRepeat) {
      while(nextAlarmTime < now) {
        nextAlarmTime += (alarmFreqHours * 3600);
      }
    }
    Serial.print("Próximo alarme definido para: ");
    Serial.println(nextAlarmTime);
    
  } else if (strcmp(command, "set_alarm_active") == 0) {
    Serial.println("Recebido comando: set_alarm_active");
    alarmIsActive = doc["value"].as<bool>();
    publishAlarmStatus(alarmIsActive);
    
  } else if (strcmp(command, "snooze") == 0) {
    Serial.println("Recebido comando: snooze");
    pararBuzzer();
    digitalWrite(ledPin, LOW);
    alarmNeedsAck = false;
    nextAlarmTime += (10 * 60);
    
  } else if (strcmp(command, "dismiss_alarm") == 0) {
    Serial.println("Recebido comando: dismiss_alarm");
    pararBuzzer();
    digitalWrite(ledPin, LOW);
    alarmNeedsAck = false;
    
  } else if (strcmp(command, "find_device") == 0) {
    Serial.println("Recebido comando: find_device");
    apitarBuzzer(500, 200, 5);
  }
}

void reconnect_mqtt() {
  while (!mqttClient.connected()) {
    Serial.print("Tentando conexão MQTT...");
    
    if (mqttClient.connect(DEVICE_ID, MQTT_USER, MQTT_PASSWORD)) {
      Serial.println("conectado!");
      mqttClient.subscribe(COMMAND_TOPIC);
      Serial.print("Assinado ao tópico: ");
      Serial.println(COMMAND_TOPIC);
      publishAlarmStatus(alarmIsActive);
    } else {
      Serial.print("falhou, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" tentando novamente em 5 segundos");
      delay(5000);
    }
  }
}

void checkButton() {
  bool reading = digitalRead(buttonPin);

  if (reading != lastButtonReading) {
    lastDebounceTimeButton = millisAgora;
  }

  if ((millisAgora - lastDebounceTimeButton) > debounceDelay) {
    if (reading != buttonStableState) {
      buttonStableState = reading; 
      if (buttonStableState == HIGH) {
        Serial.println("Botão de dispensar pressionado.");
        digitalWrite(ledPin, LOW);
        pararBuzzer();

        if (alarmNeedsAck) {
          publishEvent("dose_taken");
          alarmNeedsAck = false;
          doseMissedEventSent = false;
        }
      }
    }
  }
  
  lastButtonReading = reading;
}
void checkBoxSensor() {
  bool reading = digitalRead(reedSwitchPin);

  if (reading != lastBoxReading) {
    lastDebounceTimeBox = millisAgora;
  }

  if ((millisAgora - lastDebounceTimeBox) > debounceDelay) {
    if (reading != boxStableState) {
      boxStableState = reading;
      
      if (boxStableState == HIGH) {
        Serial.println("Caixa Aberta");
        publishEvent("box_open");
      } else {
        Serial.println("Caixa Fechada");
        publishEvent("box_closed");
      }
    }
  }
  lastBoxReading = reading;
}

void checkAlarm() {
  if (!alarmIsActive || nextAlarmTime == 0) {
    return;
  }

  timeClient.update();
  long long tempoAgoraUnix = timeClient.getEpochTime();

  if (tempoAgoraUnix >= nextAlarmTime) {
    Serial.print("ALARME! Hora atual: ");
    Serial.println(tempoAgoraUnix);
    
    alarmNeedsAck = true;
    digitalWrite(ledPin, HIGH);
    apitarBuzzer(500, 500, 3);

    doseMissedTimer = millisAgora;
    doseMissedEventSent = false;
    
    if (alarmIsRepeat) {
      nextAlarmTime += (alarmFreqHours * 3600);
    } else {
      nextAlarmTime = 0;
    }
  }
}

void checkDoseMissed() {
  if (!alarmNeedsAck || doseMissedEventSent) {
    return;
  }

  if ((millisAgora - doseMissedTimer) >= doseMissedDelay) {
    Serial.println("Alarme perdido (5 min). Publicando dose_missed.");
    publishEvent("dose_missed");
    doseMissedEventSent = true;
    alarmNeedsAck = false;
  }
}

void setup() {
  Serial.begin(115200);
  
  pinMode(reedSwitchPin, INPUT);
  pinMode(buttonPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(ledPin, LOW); 
  digitalWrite(buzzerPin, LOW);

  setup_wifi();
  timeClient.begin(); 

  Serial.print("Sincronizando hora (NTP)... ");
  while (!timeClient.forceUpdate()) {
    Serial.print(".");
    delay(500);
  }
  Serial.println(" Hora sincronizada!");
  Serial.print("Hora Unix atual: ");
  Serial.println(timeClient.getEpochTime());

  wifiClient.setCACert(ca_cert);
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);

  lastButtonReading = digitalRead(buttonPin);
  lastBoxReading = digitalRead(reedSwitchPin);
  buttonStableState = lastButtonReading;
  boxStableState = lastBoxReading;
}

void loop() {
  millisAgora = millis(); 

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi perdido. Reiniciando...");
    delay(1000);
    ESP.restart();
  }
  
  if (!mqttClient.connected()) {
    reconnect_mqtt();
  }
  
  mqttClient.loop();
  checkButton();
  checkBoxSensor();
  checkAlarm();
  checkDoseMissed();
  verificarBuzzer();
}
