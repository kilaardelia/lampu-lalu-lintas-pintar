// Commit 5: status lampu dan antrean di halaman web
#include <WiFi.h>
#include <WebServer.h>

const char* SSID = "NAMA_HOTSPOT";
const char* PASSWORD = "PASSWORD_HOTSPOT";
WebServer server(80);

const int MERAH = 25, KUNING = 26, HIJAU = 27;
const int TRIG = 5, ECHO = 18;
const int BATAS_ANTREAN = 15;  // cm

String warna = "-";
String antrean = "Belum dicek";
int sisa = 0;
long jarak = 0;

void halaman() {
  String html = "<meta charset='utf-8'><meta http-equiv='refresh' content='1'>";
  html += "<meta name='viewport' content='width=device-width'>";
  html += "<h2>Lampu Lalu Lintas Pintar</h2>";
  html += "<p>Lampu: <b>" + warna + "</b></p>";
  html += "<p>Sisa waktu: " + String(sisa) + " detik</p>";
  html += "<p>Jarak: " + String(jarak) + " cm</p>";
  html += "<p>Antrean: " + antrean + "</p>";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  pinMode(MERAH, OUTPUT);
  pinMode(KUNING, OUTPUT);
  pinMode(HIJAU, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  WiFi.begin(SSID, PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Buka di browser: http://");
  Serial.println(WiFi.localIP());

  server.on("/", halaman);
  server.begin();
}

long bacaJarak() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long durasi = pulseIn(ECHO, HIGH, 30000);
  if (durasi == 0) return -1;  // tidak terbaca
  return durasi * 0.034 / 2;   // cm
}

void tunggu(int ms) {
  unsigned long mulai = millis();
  while (millis() - mulai < ms) {
    server.handleClient();
    delay(5);
  }
}

void nyala(int pin, int detik) {
  warna = "KUNING";
  if (pin == MERAH) warna = "MERAH";
  if (pin == HIJAU) warna = "HIJAU";

  digitalWrite(pin, HIGH);
  for (sisa = detik; sisa > 0; sisa--) {
    jarak = bacaJarak();
    Serial.println(warna + " - sisa " + String(sisa) + " detik | jarak " + String(jarak) + " cm");
    tunggu(1000);
  }
  digitalWrite(pin, LOW);
}

void loop() {
  nyala(MERAH, 5);

  jarak = bacaJarak();
  int lamaHijau = 5;
  antrean = "Sepi";
  if (jarak > 2 && jarak <= BATAS_ANTREAN) {
    lamaHijau = 10;
    antrean = "Ada antrean";
  }

  nyala(HIJAU, lamaHijau);
  nyala(KUNING, 2);
}
