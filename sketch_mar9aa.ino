
//Firebase functions: https://github.com/mobizt/Firebase-ESP32/blob/master/src/README.md
#include <WiFi.h>
#include <FirebaseESP32.h>


// Thông tin WiFi
#define WIFI_SSID "D305-SV-5"                                                       //(1/4)
#define WIFI_PASSWORD "132132132"                                              //(2/4)

// Thông tin Firebase
#define FIREBASE_HOST "https://iot-cb-js-default-rtdb.firebaseio.com/"          //(3/4)
#define FIREBASE_AUTH "537yuTs3Sj6OEKiwpwJOlnpWppLSymENjsm5FaJL"                //(4/4)

// Chân GPIO của ESP32
int LED01 = 2;
int LED02 = 13;
int LED03 = 12;
int LED04 = 14;

int temp = 0;
int hum = 0;

unsigned long tg_capnhap_temp =0;
unsigned long tg_capnhap_hum =0;
const long temptime = 3000;  // 3 giây
const long humtime = 5000;   // 5 giây

// Khởi tạo Firebase
FirebaseData firebaseData;
FirebaseAuth auth;
FirebaseConfig config;
String path = "/";

void setup() {
  pinMode(LED01, OUTPUT); // Cài đặt chân LED là OUTPUT
  pinMode(LED02, OUTPUT); // Cài đặt chân LED là OUTPUT
  pinMode(LED03, OUTPUT); // Cài đặt chân LED là OUTPUT
  pinMode(LED04, OUTPUT); // Cài đặt chân LED là OUTPUT

  digitalWrite(LED01, LOW); // Tắt LED ban đầu
  digitalWrite(LED02, LOW); // Tắt LED ban đầu
  digitalWrite(LED03, LOW); // Tắt LED ban đầu
  digitalWrite(LED04, LOW); // Tắt LED ban đầu

  Serial.begin(115200); // Khởi tạo Serial Monitor với baud rate 115200
 
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD); // Kết nối WiFi
  // Chờ kết nối WiFi
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi connected.");

  // Cấu hình Firebase
  config.host = FIREBASE_HOST;
  config.signer.tokens.legacy_token = FIREBASE_AUTH;

  // Kết nối Firebase
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

void loop() {
  // Gửi Nhiệt độ (DHT11: nhiệt độ, độ ẩm KK) lên Firebase
  unsigned long thoigianhientai = millis();
  
    if (thoigianhientai - tg_capnhap_temp >= temptime) {
        tg_capnhap_temp = thoigianhientai;
        temp = random(20, 40);
        
        if (Firebase.setInt(firebaseData, "/TT_IoT/Temp", temp)) {
            Serial.print("Temp is sent to Firebase: ");
            Serial.println(temp);
        } else {
            Serial.print("Failed to send Temp: ");
            Serial.println(firebaseData.errorReason());
        }
    }

    if (thoigianhientai - tg_capnhap_hum >= humtime) {
        tg_capnhap_hum = thoigianhientai;
        hum = random(0, 100);
        
        if (Firebase.setInt(firebaseData, "/TT_IoT/Hum", hum)) {
            Serial.print("Hum is sent to Firebase: ");
            Serial.println(hum);
        } else {
            Serial.print("Failed to send Hum: ");
            Serial.println(firebaseData.errorReason());
        }
    }


  // Nhận lệnh điều khiển đèn 01 từ Firebase
  if (Firebase.getInt(firebaseData, "/TT_IoT/BULB_01")) {
    int L1 = firebaseData.intData();
    if( L1 == 1)
      digitalWrite(LED01, HIGH);
    else
      digitalWrite(LED01, LOW);
    Serial.println(L1 ? "LED01 is ON" : "LED01 is OFF");
  } else {
    Serial.print("Failed to get LED01: ");
    Serial.println(firebaseData.errorReason());
  }

    if (Firebase.getInt(firebaseData, "/TT_IoT/BULB_02")) {
    int L2 = firebaseData.intData();
    if( L2 == 1)
      digitalWrite(LED02, HIGH);
    else
      digitalWrite(LED02, LOW);
    Serial.println(L2 ? "LED02 is ON" : "LED02 is OFF");
  } else {
    Serial.print("Failed to get LED02: ");
    Serial.println(firebaseData.errorReason());
  }

    if (Firebase.getInt(firebaseData, "/TT_IoT/BULB_03")) {
    int L3 = firebaseData.intData();
    if( L3 == 1)
      digitalWrite(LED03, HIGH);
    else
      digitalWrite(LED03, LOW);
    Serial.println(L3 ? "LED03 is ON" : "LED03 is OFF");
  } else {
    Serial.print("Failed to get LED03: ");
    Serial.println(firebaseData.errorReason());
  }

    if (Firebase.getInt(firebaseData, "/TT_IoT/BULB_04")) {
    int L4 = firebaseData.intData();
    if( L4 == 1)
      digitalWrite(LED04, HIGH);
    else
      digitalWrite(LED04, LOW);
    Serial.println(L4 ? "LED04 is ON" : "LED04 is OFF");
  } else {
    Serial.print("Failed to get LED04: ");
    Serial.println(firebaseData.errorReason());
  }

  delay(1000); //delay 1s đọc 1 lần
}