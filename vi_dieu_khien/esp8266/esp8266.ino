// =============== THU VIEN CAN THIET ===============
#include <ESP8266WiFi.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>

// =============== KHAI BAO WIFI ===============
const char* ssid = "MEC-LAB"; //MEC-LAB
const char* password = "Mec-agvc"; //Mec-agvc

IPAddress local_IP(192, 168, 0, 200); // id co dinh cua esp
IPAddress gateway(192, 168, 0, 1);  // Gateway (thường là IP của router)
IPAddress subnet(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4);

WebSocketsServer webSocket = WebSocketsServer(81);

// =============== CAC BIEN CAN THIET ===============
struct Tank {
  int lvWater;
  bool autoState;
  bool pumpState;
  bool mixingState;
};

Tank tanks[5];
//tanks[0] = tankA, tanks[1] = tanksB, tanks[2] = tanksC, tanks[3] = tanksD, tanks[4] = tanksE,
void setupTanks() {
  for (int i = 0; i < 5; i++) {
    tanks[i].lvWater = 500;
    tanks[i].autoState = true;
    tanks[i].pumpState = false;
    tanks[i].mixingState = false;
    }
}

int stepProcess = 0;

// =============== HAM SETUP ===============
void setup() {
  Serial.begin(115200);
  delay(10);
  Serial.printf("\n");

  WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS);

  Serial.printf("Dang ket noi toi WiFi %s\n", ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.printf(".");
  }

  Serial.printf("\nWiFi da ket noi!\n");
  Serial.printf("Dia chi IP: %s\n", WiFi.localIP().toString().c_str());

  webSocket.begin();
  webSocket.onEvent(webSocketEvent); // dang ky ham xu ly su kien
  Serial.printf("WebSocket Server da khoi dong tren cong 81.\n");

  setupTanks();
  tanks[3].lvWater = 0;
  tanks[4].lvWater = 0;
}

// =============== HAM LOOP ===============
void loop() {
  webSocket.loop();

  getDataFromMega();

  sendToWeb();
}

// =============== XU LY CHUOI TU MEGA ===============

int getValueWater(String& data, char key) {
  int startIndex = data.indexOf(key);
  int endIndex = data.indexOf(',', startIndex);
  if (key == 'S')
    return data.substring(startIndex + 1,startIndex + 2).toInt();
  else
    return data.substring(startIndex + 1, endIndex).toInt();
}


// =============== NHAN DU LIEU TU MEGA ===============
void getDataFromMega() {
  String dataFromMega = "";
  
  if (Serial.available()) {
    dataFromMega = Serial.readStringUntil('\n'); // Đọc đến ký tự xuống dòng
    dataFromMega.trim(); // Loại bỏ khoảng trắng thừa
  }

  //nhan lenh don
  if (dataFromMega.length() == 3) {
    String startData = dataFromMega.substring(0, 2);
    bool stateData = (dataFromMega.charAt(2) - '0');
    if (startData == "aA") { tanks[0].autoState = stateData;} else
    if (startData == "aB") { tanks[1].autoState = stateData;} else
    if (startData == "aC") { tanks[2].autoState = stateData;} else
    if (startData == "pA") { tanks[0].pumpState = stateData;} else
    if (startData == "pB") { tanks[1].pumpState = stateData;} else
    if (startData == "pC") { tanks[2].pumpState = stateData;}
  }
  //nhan du lieu json
  else if (dataFromMega.length() >= 4) {
    tanks[0].lvWater = getValueWater(dataFromMega, 'A');
    tanks[1].lvWater = getValueWater(dataFromMega, 'B');
    tanks[2].lvWater = getValueWater(dataFromMega, 'C');
    tanks[3].lvWater = getValueWater(dataFromMega, 'D');
    tanks[4].lvWater = getValueWater(dataFromMega, 'E');
    stepProcess = getValueWater(dataFromMega, 'S');
  }
}

// =============== GUI DU LIEU DEN MEGA ===============
void sendToMega(String data) { Serial.println(data); }

// =============== GUI DU LIEU DEN WEB ===============
void sendToWeb () {
  static unsigned long lastClientSendTime = 0;
  const long clientSendInterval = 200;

  if (millis() - lastClientSendTime >= clientSendInterval) {
    StaticJsonDocument<300> doc;

    doc["lvWaterA"] = tanks[0].lvWater;
    doc["lvWaterB"] = tanks[1].lvWater;
    doc["lvWaterC"] = tanks[2].lvWater;
    doc["lvWaterD"] = tanks[3].lvWater;
    doc["lvWaterE"] = tanks[4].lvWater;
    doc["pumpA"] = tanks[0].pumpState;
    doc["pumpB"] = tanks[1].pumpState;
    doc["pumpC"] = tanks[2].pumpState;
    doc["autoA"] = tanks[0].autoState;
    doc["autoB"] = tanks[1].autoState;
    doc["autoC"] = tanks[2].autoState;
    doc["stepProcess"] = stepProcess;

    String jsonOutput;
    serializeJson(doc, jsonOutput);
    webSocket.broadcastTXT(jsonOutput);

    lastClientSendTime = millis();
  }
}



// =============== XU LY SU KIEN WEBSOCKET ===============
void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  switch (type) {

    //ngat ket noi
    case WStype_DISCONNECTED: 
      Serial.printf("[%u] Ngat ket noi!\n", num); break;

    //ket noi
    case WStype_CONNECTED: {
      IPAddress ip = webSocket.remoteIP(num);
      Serial.printf("[%u] Ket noi tu %d.%d.%d.%d url: %s\n", num, ip[0], ip[1], ip[2], ip[3], payload);
      webSocket.sendTXT(num, "Ket noi thanh cong!");
      break;
    }

    //nhan tin hieu tu web
    case WStype_TEXT: {
      String message = String((char*)payload);

      if (message.startsWith("{")) {//neu la json
        StaticJsonDocument<200> doc;
        DeserializationError error = deserializeJson(doc, message);

        if (error) {webSocket.broadcastTXT("Loi dinh dang JSON khi gui cau hinh!");return;}

        int ratioA = doc["ratioA"];
        int ratioB = doc["ratioB"];
        int ratioC = doc["ratioC"];
        int timeProcess = doc["timeProcess"];

        //cau tao chuoi "R,A100,B200,C300,T10"
        sendToMega("R,A"+String(ratioA)+",B"+String(ratioB)+",C"+String(ratioC)+",T"+String(timeProcess));

      } else { sendToMega(message); } //neu la lenh don
    }
  }
}
