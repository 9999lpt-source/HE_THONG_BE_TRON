// ==================== PHAN KHAI BAO ====================
//chan relay 
const int relayPins[15] = {13, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 14, 15, 16, 17};

//chan input
const int inputPins[4] = {A8, A9, A10, A11};
int valueInput[4];

//doi tuong be chinh
struct Tank {
  int maxWater;
  int lvWater;
  int ratio;
  int reduction; //mo phong giam muc nuoc
  bool autoState;
  bool pumpState;
  bool flushState;
};

//tao cac be
Tank tanks[5];

//ham cau hinh thong so cac be
void setupTanks() {
  for (int i = 0; i < 5; i++) {
    tanks[i].maxWater = 1000;
    tanks[i].lvWater = 0;
    tanks[i].ratio = 0;
    tanks[i].reduction = 0;
    tanks[i].autoState = true;
    tanks[i].pumpState = false;
    tanks[i].flushState = false;
  }
}

//buoc quy trinh
int stepProcess = 0;
bool nextProcess = false;
int tempLvWaterE = 0;

//bo dem thoi gian tron
unsigned long startStepProcess = 0;
int timeProcess = 0;

// ==================== HAM SETUP ====================
void setup() {

  //khoi tao cac cong
  Serial.begin(115200);
  Serial1.begin(115200);

  //cau hinh cac chan relay
  for (int i = 0; i < 15; i++) {
    pinMode(relayPins[i], OUTPUT);
    digitalWrite(relayPins[i], LOW);
  }

  digitalWrite(0, HIGH);

  //cau hinh thong so cac be
  setupTanks();
  tanks[3].maxWater = 500;
  tanks[4].maxWater = 3000;
  tanks[3].lvWater = 0;
  tanks[4].lvWater = 0;

  Serial.println("Mega san sang!");

  //gui du lieu lan dau
  readInput();
  for(int i = 0; i < 4; i++) {
    int newLvWater = map(valueInput[i], 0, 1023, 0, tanks[i].maxWater);
    tanks[i].lvWater = newLvWater;
  }
  sendDataToEsp();

  sendCmdToEsp("p", 'A', tanks[0].pumpState ? 1: 0);
  sendCmdToEsp("p", 'B', tanks[1].pumpState ? 1: 0);
  sendCmdToEsp("p", 'C', tanks[2].pumpState ? 1: 0);
  sendCmdToEsp("a", 'A', tanks[0].autoState ? 1: 0);
  sendCmdToEsp("a", 'B', tanks[1].autoState ? 1: 0);
  sendCmdToEsp("a", 'C', tanks[2].autoState ? 1: 0);

}

// ==================== HAM LOOP ====================
void loop() {

  getCmdfromEsp();

  static unsigned long previousMillis = 0;
  const long interval = 200;

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    readInput();
    
    upLvWater(0, 0, 1023);
    upLvWater(1, 0, 1023);
    upLvWater(2, 0, 1023);
    upLvWater(3, 0, 1023);

    autoOffPump();
  }
  
  runProcess();
}

// ==================== DOC GIA TRI INPUT ====================
void readInput() {
  for (int i = 0; i < 4; i++) {
    valueInput[i] = analogRead(inputPins[i]);

    if (valueInput[i] <= 50) {
      valueInput[i] = 0;
    }

    if (valueInput[i] >= 960) {
      valueInput[i] = 1023;
    }
  }
}

// ==================== GUI DU LIEU DEN ESP ====================
void sendDataToEsp() {
  String data =
    "["
    "A"+String(tanks[0].lvWater)+
    ",B"+String(tanks[1].lvWater)+
    ",C"+String(tanks[2].lvWater)+
    ",D"+String(tanks[3].lvWater)+
    ",E"+String(tanks[4].lvWater)+
    ",S"+String(stepProcess)+
    "]";
    Serial.println(data);
    Serial1.println(data);
}

// ==================== CAP NHAT GIA TRI NUOC CAC BE ====================
void upLvWater(int tank, int minLimWater, int maxLimWater) {
  int newLvWater = map(valueInput[tank], minLimWater, maxLimWater, 0, tanks[tank].maxWater);
  bool boolPump = (tanks[tank].pumpState && (newLvWater >= tanks[tank].lvWater + 5));
  bool boolFlush = (tanks[tank].flushState && (newLvWater <= tanks[tank].lvWater - 5));

  if (boolFlush) {
    tanks[tank].reduction += tanks[tank].lvWater - newLvWater;
  }

  if (boolPump || boolFlush) {
    tanks[tank].lvWater = newLvWater;
    sendDataToEsp();
  }
}



// ==================== PHAN HOI TIN HIEU ESP ====================
void sendCmdToEsp(String keyMode, char keyTank, int state) {
  int numTank;
  if (keyTank == 'A') numTank = 9; else
  if (keyTank == 'B') numTank = 10; else
  if (keyTank == 'C') numTank = 11;

  digitalWrite(relayPins[numTank], (bool)state);

  String cmd = keyMode + String(keyTank) + String(state);
  Serial.println(cmd);
  Serial1.println(cmd);
}

// ==================== TU DONG BAT/TAT BOM ====================
void autoOffPump() {
  char pumpTank[3] = {'A', 'B', 'C'};

  for (int i = 0; i < 3; i++) {
    
    if (tanks[i].pumpState && tanks[i].lvWater >= tanks[i].maxWater) {
      tanks[i].lvWater = tanks[i].maxWater;
      tanks[i].pumpState = false;
      sendCmdToEsp("p", pumpTank[i], 0);
    }
    else if (tanks[i].autoState && !tanks[i].pumpState && tanks[i].lvWater <= 0) {
      tanks[i].lvWater = 0;
      tanks[i].pumpState = true;
      sendCmdToEsp("p", pumpTank[i], 1);
    }
  }
}

// ==================== CAP NHAT TRANG THAI BOM VA AUTO ====================
void UpPump(Tank &tank, char keyTank, char charState) {
  int intState = charState - '0';
  int limWater = 0.9 * tank.maxWater;
  if ((bool)intState && (tank.lvWater >= limWater)) {
    intState = 0;
  }
  tank.pumpState = (bool)intState;
  sendCmdToEsp("p", keyTank, intState);
}

void UpAuto(Tank &tank, char keyTank, char charState) {
  int intState = charState - '0';
  tank.autoState = (bool)intState;
  sendCmdToEsp("a", keyTank, intState);
}

// ==================== XU DU LIEU QUY TRINH ====================
int getValueProcess(String& data, char key) {
  int startIndex = data.indexOf(key);
  int endIndex = data.indexOf(',', startIndex);
  if (key == 'T') {
    return data.substring(startIndex + 1).toInt();
  }
  else {
    return data.substring(startIndex + 1, endIndex).toInt();
  }
}

// ==================== NHAN DU LIEU TU ESP ====================
void getCmdfromEsp() {
  String cmdFromEsp = "";

  if (Serial1.available()) {
    cmdFromEsp = Serial1.readStringUntil('\n');
    cmdFromEsp.trim();
  }

  if (cmdFromEsp.length() == 0) return;

  char startCmd = cmdFromEsp.charAt(0);

  //nhan lenh don
  if (cmdFromEsp.length() == 3) {
    char keyTank = cmdFromEsp.charAt(1);
    char valueState = cmdFromEsp.charAt(2);
    if (startCmd == 'p') {
      Serial.print("Gui lenh thanh cong: ");
      if (keyTank == 'A') { UpPump(tanks[0], keyTank, valueState); } else
      if (keyTank == 'B') { UpPump(tanks[1], keyTank, valueState); } else
      if (keyTank == 'C') { UpPump(tanks[2], keyTank, valueState); }
    }
    else if (startCmd == 'a') {
      Serial.print("Gui lenh thanh cong: ");
      if (keyTank == 'A') { UpAuto(tanks[0], keyTank, valueState); } else
      if (keyTank == 'B') { UpAuto(tanks[1], keyTank, valueState); } else
      if (keyTank == 'C') { UpAuto(tanks[2], keyTank, valueState); }
    }
  }

  //nhan du lieu bat dau quy trinh
  else if (cmdFromEsp.length() > 3 && startCmd == 'R') {
    tanks[0].ratio = getValueProcess(cmdFromEsp, 'A');
    tanks[1].ratio = getValueProcess(cmdFromEsp, 'B');
    tanks[2].ratio = getValueProcess(cmdFromEsp, 'C');
    timeProcess = getValueProcess(cmdFromEsp, 'T');
    stepProcess = 1;
    nextProcess = true;
  }
  else {
  Serial.println("Loi du lieu: " + cmdFromEsp);
  }
}

// ==================== HAM HO TRO QUY TRINH ====================

// bat tat relay
void toggleRelay(int numRelayOff, int numRelayOn) {
  digitalWrite(relayPins[numRelayOff], LOW);
  digitalWrite(relayPins[numRelayOn], HIGH);
}

//ham xa nuoc vao D
void flushToD (int tank, int numRelayOff,  int numRelayOn) {
  if (nextProcess) {
    nextProcess = false;
    tanks[tank].reduction = 0;
    tanks[tank].flushState = true;
    tanks[3].pumpState = true;
    toggleRelay(numRelayOff, numRelayOn);
    sendDataToEsp();
  }
  else {
    bool boolTanks = (tanks[tank].reduction >= tanks[tank].ratio);
    bool boolTankD = (tanks[3].lvWater >= tanks[tank].ratio);

    //dung xa be thanh phan
    if (boolTanks) {tanks[tank].flushState = false;}
    
    //dung tang be D
    if (boolTankD) {tanks[3].pumpState = false;}

    //chuyen sang buoc tiep theo
    if (boolTanks && boolTankD) {
      tanks[tank].reduction = 0;
      nextProcess = true;
      stepProcess++;
    }
  }
}

//ham xa nuoc vao E
void flushToE(int numRelayOff, int numRelayOn) {
  if (nextProcess) {
    nextProcess = false;
    tanks[3].reduction = 0;
    tanks[3].flushState = true;
    tempLvWaterE = tanks[4].lvWater;
    sendDataToEsp();
    toggleRelay(numRelayOff, numRelayOn);

  }
  else {

    tanks[4].lvWater = tempLvWaterE + tanks[3].reduction;

    if (tanks[3].lvWater <= 0) {
      tanks[3].flushState = false;
      tempLvWaterE = 0;
      nextProcess = true;
      stepProcess++;
    }
  }
}

//tron nguyen lieu
void mixingProcess(int numRelayOff, int numRelayOn) {
  if (nextProcess) {
    nextProcess = false;
    startStepProcess = millis();
    sendDataToEsp();
    toggleRelay(numRelayOff, numRelayOn);
    
  }
  else {
    if (millis() - startStepProcess >= timeProcess * 1000UL) {
      nextProcess = true;
      stepProcess++;
    }
  }
}

//xa ra ngoai
void flushOut(int numRelayOff, int numRelayOn) {
  static unsigned long lastFlushTime = 0; 
  const long flushInterval = 200;

  if (nextProcess) {
    nextProcess = false;
    lastFlushTime = millis(); 
    sendDataToEsp();
    toggleRelay(numRelayOff, numRelayOn);
  }
  else {
    unsigned long currentTime = millis();
    
    if (tanks[4].lvWater > 0 && currentTime - lastFlushTime >= flushInterval) {
      lastFlushTime = currentTime;
      
      tanks[4].lvWater -= 10; 
      if (tanks[4].lvWater <= 0) {
        tanks[4].lvWater = 0;
      }
      
      sendDataToEsp();
    }
    
    if (tanks[4].lvWater <= 0) {
      tanks[4].lvWater = 0;
      stepProcess = 0;
      sendDataToEsp();
      toggleRelay(8, 0);
    }
  }
}

// ==================== THUC HIEN CHAY QUY TRINH ====================

void runProcess() {

  switch (stepProcess) {

    case 0: break;

    case 1: flushToD(0, 0, 1); break;

    case 2: flushToE(1, 2); break;

    case 3: flushToD(1, 2, 3); break;

    case 4: flushToE(3, 4); break;

    case 5: flushToD(2, 4, 5); break;

    case 6: flushToE(5, 6); break;

    case 7: mixingProcess(6, 7); break;

    case 8: flushOut(7, 8); break;
  }
}
