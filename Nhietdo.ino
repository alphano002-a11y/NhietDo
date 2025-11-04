#include <WiFi.h>
#include <ESPmDNS.h>
#include "DHT.h"

#define DHTPIN 5       // Chân nối cảm biến DHT11
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

//⚙️ Thay tên WiFi và mật khẩu của bạn ở đây
const char* ssid = "HUIT_SV";       // Tên Wi-Fi phát từ điện thoại
const char* password = "12345678";  // Mật khẩu Wi-Fi

WiFiServer server(80);

void setup() {
  Serial.begin(115200);
  delay(1000);
  dht.begin();

  Serial.println();
  Serial.print("📶 Đang kết nối WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  int dem = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    dem++;
    if (dem > 40) {  // 20 giây timeout
      Serial.println("\n⚠️ Không kết nối được WiFi!");
      return;
    }
  }

  Serial.println("\n✅ Đã kết nối WiFi!");
  Serial.print("🔗 IP: ");
  Serial.println(WiFi.localIP());

  if (MDNS.begin("esp32")) {
    Serial.println("🌐 Truy cập nhanh: http://esp32.local");
  }

  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  Serial.println("🟢 Client mới kết nối");
  String request = client.readStringUntil('\r');
  client.flush();

  float humi = dht.readHumidity();
  float tempC = dht.readTemperature();

  if (isnan(humi) || isnan(tempC)) {
    humi = tempC = 0;
  }

  // Gửi trang HTML
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("Connection: close");
  client.println();
  client.println("<!DOCTYPE html><html>");
  client.println("<head><meta charset='UTF-8'>");
  client.println("<meta http-equiv='refresh' content='3'>");
  client.println("<title>ESP32 DHT11 Monitor</title>");
  client.println("<style>");
  client.println("body{font-family:Arial;text-align:center;background:#eef;padding:20px;}");
  client.println(".card{background:#fff;padding:20px;border-radius:15px;display:inline-block;"
                 "box-shadow:0 0 10px rgba(0,0,0,0.2);}");
  client.println("h1{color:#007bff;}");
  client.println("</style></head><body>");
  client.println("<div class='card'>");
  client.println("<h1>🌡️ Giám sát Nhiệt độ & Độ ẩm</h1>");
  client.print("<p><b>Nhiệt độ:</b> ");
  client.print(tempC);
  client.println(" °C</p>");
  client.print("<p><b>Độ ẩm:</b> ");
  client.print(humi);
  client.println(" %</p>");
  client.println("<p><small>Cập nhật tự động mỗi 3 giây</small></p>");
  client.println("</div></body></html>");

  delay(1);
  Serial.println("🔴 Đóng kết nối client.");
}
