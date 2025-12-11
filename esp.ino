#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>


const char* WIFI_SSID = "udvc";  //ชื่อ wifi
const char* WIFI_PASS = "12345678"; //รหัสwifi
const char* MQTT_HOST = "192.168.100.102"; //เครื่องที่มี mqtt
const char* MQTT_TOPIC = "sensor/room1/data"; //topic สำหรับ nodered

DHT dht(4, DHT11); //กำหนดขานำเข้าข้อมูล และ ระบุรุ่นเซ็นเซอร์
WiFiClient wifi;
PubSubClient mqtt(wifi);


void connectWIFI(){
  WiFi.begin(WIFI_SSID,WIFI_PASS);
  while(WiFi.status() != WL_CONNECTED) delay(200);
  Serial.println(WiFi.status() == WL_CONNECTED ? "WIFI OK":"WIFI NOT OK");
  Serial.println("------------------------------------------------");
}

void connectMQTT(){
  while(!mqtt.connected()){
    Serial.print("MQTT connecting...");
    if(mqtt.connect("esp32-client")){
      Serial.print("SUCCESS");
      Serial.println("------------------------------------------------");
    }else{
      Serial.print("FAIL retry 2sec");
      Serial.println("------------------------------------------------");
      delay(2000);
    }
  }
}

void setup(){
  Serial.begin(115200);
  dht.begin();
  connectWIFI();
  mqtt.setServer(MQTT_HOST, 1883);
}

void loop() {
  if(!mqtt.connected()) connectMQTT();
  mqtt.loop();
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if(isnan(t) || isnan(h)){
    Serial.print("read Error");
    delay(1000);
    return;
  }

  
  String json = "{\"temp\":" +String(t)+",\"humid\":"+ String(h)+"}";
  mqtt.publish(MQTT_TOPIC, json.c_str());
  Serial.println(json);
  delay(5000);
}