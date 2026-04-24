#include <WiFi.h>
#include <PubSubClient.h>

// Configurações de Wi-Fi
const char* ssid = "FIEP-CONV";
const char* password = "#Industriamaisforte";

// CONFIGURAÇÃO CRUCIAL: IP do computador onde o Docker está rodando
const char* mqtt_server = "192.168.208.1"; 

WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  client.setServer(mqtt_server, 1883); // Porta padrão do MQTT
}

void reconnect() {
  while (!client.connected()) {
    if (client.connect("ESP32_Cliente")) {
      Serial.println("Conectado ao Broker!");
    } else {
      delay(5000);
    }
  }
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // Publica uma mensagem a cada 5 segundos
  String mensagem = "Temperatura: 25C";
  client.publish("projeto/sensor", mensagem.c_str());
  
  Serial.println("Mensagem enviada: " + mensagem);
  delay(5000);
}