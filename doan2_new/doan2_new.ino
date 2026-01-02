#include <Wire.h>
#include <RTClib.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <HardwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// ======================

// import graphic ss1306
const unsigned char epd_bitmap_png_thuoc [] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xc0, 
	0x00, 0x00, 0x10, 0x60, 0x00, 0x00, 0x4f, 0x10, 0x00, 0x00, 0x90, 0x18, 0x00, 0x01, 0x00, 0x0c, 
	0x00, 0x04, 0x00, 0x0c, 0x00, 0x08, 0x00, 0x04, 0x00, 0x18, 0x00, 0x04, 0x00, 0x7c, 0x00, 0x04, 
	0x00, 0xfe, 0x00, 0x04, 0x01, 0xff, 0x00, 0x0c, 0x07, 0xff, 0x80, 0x0c, 0x0f, 0xff, 0x80, 0x18, 
	0x1f, 0xff, 0xc0, 0x30, 0x3f, 0xff, 0xc0, 0x40, 0x3f, 0xff, 0xe1, 0x80, 0x3f, 0xff, 0xe3, 0x00, 
	0x3f, 0xff, 0xe4, 0x00, 0x3f, 0xff, 0xf8, 0x00, 0x3f, 0xff, 0xf0, 0x00, 0x3f, 0xff, 0xc0, 0x00, 
	0x3f, 0xff, 0x80, 0x00, 0x1f, 0xff, 0x00, 0x00, 0x0f, 0xfc, 0x00, 0x00, 0x0f, 0xf8, 0x00, 0x00, 
	0x03, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
const unsigned char epd_bitmap_png_loading [] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x80, 0x00, 0x01, 0xe2, 0x40, 0x00, 
	0x06, 0x14, 0x20, 0x00, 0x0c, 0x0c, 0x23, 0x80, 0x08, 0x0e, 0x64, 0x40, 0x18, 0x07, 0xc8, 0x20, 
	0x18, 0x04, 0x09, 0x20, 0x08, 0x04, 0x08, 0x40, 0x08, 0x08, 0x04, 0xc0, 0x1e, 0x18, 0x03, 0x00, 
	0x30, 0xf0, 0x00, 0x70, 0x60, 0x40, 0x00, 0x88, 0x40, 0x60, 0x01, 0x04, 0x40, 0x20, 0x01, 0x64, 
	0x40, 0x60, 0x01, 0x04, 0x40, 0x40, 0x01, 0x88, 0x20, 0xc0, 0x00, 0x70, 0x1f, 0x30, 0x03, 0x80, 
	0x04, 0x10, 0x0c, 0x40, 0x08, 0x08, 0x08, 0x20, 0x08, 0x0b, 0xd3, 0x20, 0x08, 0x0c, 0x33, 0x20, 
	0x0c, 0x08, 0x18, 0x20, 0x06, 0x19, 0x94, 0x40, 0x03, 0x69, 0x93, 0x80, 0x00, 0x88, 0x10, 0x00, 
	0x00, 0x04, 0x20, 0x00, 0x00, 0x03, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
const unsigned char epd_bitmap_png_warning [] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x01, 0x80, 0x00, 0x00, 0x02, 0x40, 0x00, 0x00, 0x01, 0x80, 0x00, 0x00, 0x05, 0xa0, 0x00, 
	0x00, 0x0b, 0xd0, 0x00, 0x00, 0x03, 0xc0, 0x00, 0x00, 0x17, 0xe8, 0x00, 0x00, 0x0f, 0xe0, 0x00, 
	0x00, 0x0e, 0x70, 0x00, 0x00, 0x5e, 0x7a, 0x00, 0x00, 0x1e, 0x78, 0x00, 0x00, 0xbe, 0x7c, 0x00, 
	0x01, 0x3e, 0x7c, 0x80, 0x00, 0x7e, 0x7e, 0x00, 0x02, 0xfe, 0x7e, 0x00, 0x00, 0xfe, 0x7f, 0x00, 
	0x01, 0xff, 0xff, 0x80, 0x09, 0xfe, 0x7f, 0x80, 0x03, 0xfc, 0x3f, 0xc0, 0x07, 0xfc, 0x3f, 0xc0, 
	0x27, 0xff, 0xff, 0xe4, 0x0f, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
const unsigned char epd_bitmap_png_dosemissed [] PROGMEM = {
	0x00, 0x3f, 0xfc, 0x00, 0x00, 0xff, 0xff, 0x00, 0x01, 0xfc, 0x3f, 0x80, 0x07, 0xc0, 0x03, 0xe0, 
	0x0f, 0x00, 0x00, 0xf0, 0x1e, 0x00, 0x00, 0x78, 0x1c, 0x00, 0x00, 0x38, 0x38, 0x00, 0x00, 0x1c, 
	0x70, 0x00, 0x00, 0x0e, 0x70, 0x00, 0x00, 0x0e, 0xe0, 0x30, 0x0c, 0x07, 0xe0, 0xf8, 0x1f, 0x07, 
	0xe0, 0xf8, 0x1f, 0x07, 0xc0, 0xf8, 0x1f, 0x03, 0xc0, 0x30, 0x0c, 0x03, 0xc0, 0x00, 0x00, 0x03, 
	0xc0, 0x00, 0x00, 0x03, 0xc0, 0x00, 0x00, 0x03, 0xc0, 0x0f, 0xf0, 0x03, 0xe0, 0x3f, 0xfc, 0x07, 
	0xe0, 0x7f, 0xfe, 0x07, 0xe0, 0xf8, 0x0f, 0x07, 0x70, 0xe0, 0x07, 0x0e, 0x70, 0x40, 0x02, 0x0e, 
	0x38, 0x00, 0x00, 0x1c, 0x1c, 0x00, 0x00, 0x38, 0x1e, 0x00, 0x00, 0x78, 0x0f, 0x00, 0x00, 0xf0, 
	0x07, 0xc0, 0x03, 0xe0, 0x01, 0xfc, 0x3f, 0x80, 0x00, 0xff, 0xff, 0x00, 0x00, 0x3f, 0xfc, 0x00
};
const unsigned char epd_bitmap_png_dosetaken [] PROGMEM = {
	0x00, 0x3f, 0xfc, 0x00, 0x00, 0xff, 0xff, 0x00, 0x01, 0xff, 0xff, 0x80, 0x07, 0xf8, 0x1f, 0xe0, 
	0x0f, 0xc0, 0x03, 0xf0, 0x1f, 0x00, 0x00, 0xf8, 0x1e, 0x00, 0x00, 0x78, 0x3c, 0x00, 0x00, 0x3c, 
	0x78, 0x00, 0x00, 0x1e, 0x78, 0xf8, 0x0f, 0x1e, 0xf1, 0xfc, 0x3f, 0x8f, 0xf1, 0xfc, 0x3f, 0x8f, 
	0xe1, 0xfc, 0x3f, 0x87, 0xe1, 0xdc, 0x3b, 0x87, 0xe0, 0x00, 0x00, 0x07, 0xe0, 0x00, 0x00, 0x07, 
	0xe0, 0x00, 0x00, 0x07, 0xe0, 0x00, 0x00, 0x07, 0xe0, 0x70, 0x0e, 0x07, 0xe0, 0x7c, 0x3e, 0x0f, 
	0xf0, 0x7f, 0xfe, 0x0f, 0xf0, 0x3f, 0xfc, 0x0f, 0x78, 0x0f, 0xf0, 0x1e, 0x78, 0x01, 0x80, 0x3e, 
	0x3c, 0x00, 0x00, 0x3c, 0x1e, 0x00, 0x00, 0x18, 0x1f, 0x00, 0x00, 0x00, 0x0f, 0xc0, 0x03, 0x80, 
	0x07, 0xf8, 0x1f, 0x80, 0x01, 0xff, 0xff, 0x80, 0x00, 0xff, 0xff, 0x00, 0x00, 0x3f, 0xfc, 0x00
};
// RTC
RTC_DS3231 rtc;
DateTime cachedNow;
int lastSecond = -1;


// ====================================================
// WIFI
const char* ssid     = "HUY PHAT";
const char* password = "huyphat123";
String server = "http://192.168.100.5:8000";

// ====================================================
// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
TaskHandle_t oledTaskHandle;
SemaphoreHandle_t oledMutex;
volatile bool isShowingStatus = false;

// ====================================================
// DFPLAYER
#define DFPLAYER_RX 16
#define DFPLAYER_TX 17
HardwareSerial dfSerial(2);
DFRobotDFPlayerMini myDFPlayer;

// ---- sound state ----
bool waitingSoundActive = false;
TickType_t lastPlayTick = 0;
const TickType_t WAIT_SOUND_DURATION = pdMS_TO_TICKS(4000);

// ====================================================
// SERVO
Servo servoMorning;
Servo servoNoon;
Servo servoNight;

#define SERVO_MORNING_PIN 25
#define SERVO_NOON_PIN    26
#define SERVO_NIGHT_PIN   27

const int SERVO_CLOSED_ANGLE = 180;
const int SERVO_OPEN_ANGLE   = 120;

// ====================================================
// SENSOR
#define SENSOR_PIN 33

// ====================================================
// SCHEDULE
const int NUM_DOSES = 3;
int doseHours[NUM_DOSES]   = {8, 10, 18};
int doseMinutes[NUM_DOSES]= {0, 0, 0};
bool hasRotated[NUM_DOSES]= {false, false, false};

// ====================================================
// TASK MEDICINE
TaskHandle_t medicineTaskHandle = NULL;
volatile bool medicineTaskRunning = false;


struct MedicineTaskParam {
  int doseIndex;
};

// ====================================================
// WIFI
bool connectWiFi(uint32_t timeoutMs = 5000) {
  if (WiFi.status() == WL_CONNECTED) return true;

  WiFi.begin(ssid, password);
  uint32_t start = millis();

  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - start > timeoutMs) {
      Serial.println("[WiFi] connect timeout");
      return false;   
    }
    vTaskDelay(pdMS_TO_TICKS(200)); 
  }

  Serial.println("[WiFi] connected");
  return true;
}

//
void wifiTask(void *pv) {
  for (;;) {
    if (WiFi.status() != WL_CONNECTED) {
      connectWiFi(4000);   // thử 4s
    }
    vTaskDelay(pdMS_TO_TICKS(5000)); // 5s thử lại
  }
}

// ====================================================
// OLED MAIN UI
void oledmain(DateTime now) {
  if (xSemaphoreTake(oledMutex, 50) == pdTRUE) {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.drawBitmap(48, 0, epd_bitmap_png_thuoc, 32, 32, SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 36);
    display.printf("%02d:%02d | %02d:%02d | %02d:%02d",
      doseHours[0], doseMinutes[0],
      doseHours[1], doseMinutes[1],
      doseHours[2], doseMinutes[2]
    );
    display.setCursor(0, 52);
    display.printf("Time: %02d:%02d:%02d",
      now.hour(), now.minute(), now.second()
    );
    display.display();
    xSemaphoreGive(oledMutex);
  }
}

// ====================================================
// OLED TASK
void oledTask(void *pv) {
  for (;;) {
    DateTime now = rtc.now();

    // Chỉ cập nhật khi RTC đổi giây
    if (now.second() != lastSecond) {
      cachedNow = now;
      lastSecond = now.second();
    }

    if (!isShowingStatus) {
      oledmain(cachedNow);
    }

    vTaskDelay(pdMS_TO_TICKS(50));
  }
}


// ====================================================
// SHOW STATUS
void showStatus(String msg, const unsigned char* icon = NULL, int w = 0, int h = 0) {
  isShowingStatus = true;
  if (xSemaphoreTake(oledMutex, 200) == pdTRUE) {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    int yOffset = 0;
    if (icon) {
      int x = (SCREEN_WIDTH - w) / 2;
      display.drawBitmap(x, 0, icon, w, h, SSD1306_WHITE);
      yOffset = h + 4;
    }
    display.setCursor(4, yOffset);
    display.println(msg);
    display.display();
    xSemaphoreGive(oledMutex);
  }
}

// ====================================================
// SOUND
void startWaitingSound() {
  waitingSoundActive = true;
  lastPlayTick = xTaskGetTickCount();
  myDFPlayer.play(2);
}

void stopWaitingSound() {
  waitingSoundActive = false;
  myDFPlayer.stop();
}

void updateWaitingSound() {
  if (!waitingSoundActive) return;

  if (xTaskGetTickCount() - lastPlayTick >= WAIT_SOUND_DURATION) {
    myDFPlayer.play(2);
    lastPlayTick = xTaskGetTickCount();
  }
}

// ====================================================
// SERVER
void sendStatusToServer(int doseIndex, bool taken) {
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;
  http.begin(server + "/api/update_status/");
  http.addHeader("Content-Type", "application/json");

  String slot;
  if (doseIndex == 0) slot = "morning";
  if (doseIndex == 1) slot = "noon";
  if (doseIndex == 2) slot = "night";

  String json = "{\"slot\":\"" + slot + "\",\"taken\":" + (taken ? "true" : "false") + "}";
  http.POST(json);
  http.end();
}

// ====================================================
// UPDATE SCHEDULE 
void updateScheduleFromServer() {
  if (WiFi.status() != WL_CONNECTED) return;


  HTTPClient http;
  http.setTimeout(4000);
  http.begin(server + "/api/schedule/");

  if (http.GET() == 200) {
    DynamicJsonDocument doc(256);
    deserializeJson(doc, http.getString());

    if (doc["time_morning"])
      sscanf(doc["time_morning"], "%d:%d", &doseHours[0], &doseMinutes[0]);
    if (doc["time_noon"])
      sscanf(doc["time_noon"], "%d:%d", &doseHours[1], &doseMinutes[1]);
    if (doc["time_night"])
      sscanf(doc["time_night"], "%d:%d", &doseHours[2], &doseMinutes[2]);
  }
  http.end();
}

// ====================================================
// SCHEDULE TASK
void scheduleTask(void *pv) {
  for (;;) {
    updateScheduleFromServer();
    vTaskDelay(pdMS_TO_TICKS(10000));
  }
}

// ====================================================
// SERVO
void openServoForDose(int doseIndex) {
  Servo* s = nullptr;

  if (doseIndex == 0) s = &servoMorning;
  if (doseIndex == 1) s = &servoNoon;
  if (doseIndex == 2) s = &servoNight;

  if (s) {
    s->write(SERVO_OPEN_ANGLE);
    vTaskDelay(pdMS_TO_TICKS(2000));
    s->write(SERVO_CLOSED_ANGLE);
  }
}

// ====================================================
// MEDICINE TASK
void medicineTask(void *pv) {
  MedicineTaskParam *param = (MedicineTaskParam *)pv;
  int doseIndex = param->doseIndex;
  delete param;

  TickType_t startTick = xTaskGetTickCount();
  const TickType_t TIMEOUT = pdMS_TO_TICKS(30000);
  bool taken = false;
  
  showStatus("Take your medicine", epd_bitmap_png_warning, 32, 32);
  startWaitingSound();

  while (xTaskGetTickCount() - startTick < TIMEOUT) {
    updateWaitingSound();

    if (analogRead(SENSOR_PIN) < 3500) {
      taken = true;
      stopWaitingSound();
      myDFPlayer.play(1);
      openServoForDose(doseIndex);
      showStatus("Dose taken!", epd_bitmap_png_dosetaken, 32, 32);
      break;
    }
    vTaskDelay(pdMS_TO_TICKS(200));
  }

  if (!taken) {
    stopWaitingSound();
    myDFPlayer.play(3);
    showStatus("Dose missed!", epd_bitmap_png_dosemissed, 32, 32);
  }

  sendStatusToServer(doseIndex, taken);
  vTaskDelay(pdMS_TO_TICKS(1500));

  isShowingStatus = false;
  medicineTaskRunning = false;
  vTaskDelete(NULL);
}

// ====================================================
void setup() {
  Serial.begin(115200);
  Wire.begin();
  rtc.begin();

  oledMutex = xSemaphoreCreateMutex();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.display();

  servoMorning.attach(SERVO_MORNING_PIN);
  servoNoon.attach(SERVO_NOON_PIN);
  servoNight.attach(SERVO_NIGHT_PIN);
  servoMorning.write(180);
  servoNoon.write(180);
  servoNight.write(180);

  

  dfSerial.begin(9600, SERIAL_8N1, DFPLAYER_RX, DFPLAYER_TX);
  myDFPlayer.begin(dfSerial);
  myDFPlayer.volume(25);
  xTaskCreatePinnedToCore(
      wifiTask,
      "WiFi Task",
      4096,
      NULL,
      1,
      NULL,
      0
    );
  xTaskCreatePinnedToCore(
    scheduleTask,
    "Schedule Task",
    4096,
    NULL,
    1,
    NULL,
    0
  );

  xTaskCreate(oledTask, "OLED Task", 4096, NULL, 1, &oledTaskHandle);
}

// ====================================================
void loop() {
  DateTime now = cachedNow;


  for (int i = 0; i < NUM_DOSES; i++) {
    if (now.hour() == doseHours[i] &&
        now.minute() == doseMinutes[i] &&
        !hasRotated[i] &&
        !medicineTaskRunning) {

      hasRotated[i] = true;
      medicineTaskRunning = true;

      MedicineTaskParam *param = new MedicineTaskParam;
      param->doseIndex = i;

      xTaskCreate(
        medicineTask,
        "Medicine Task",
        4096,
        param,
        2,
        &medicineTaskHandle
      );
    }

    if (now.minute() != doseMinutes[i]) {
      hasRotated[i] = false;
    }
  }
}
