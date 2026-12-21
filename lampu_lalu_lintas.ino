// Commit 2: sensor membaca jarak kendaraan
const int MERAH = 25, KUNING = 26, HIJAU = 27;
const int TRIG = 5, ECHO = 18;

void setup() {
  Serial.begin(115200);
  pinMode(MERAH, OUTPUT);
  pinMode(KUNING, OUTPUT);
  pinMode(HIJAU, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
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

void nyala(int pin, int detik) {
  digitalWrite(pin, HIGH);
  for (int i = 0; i < detik; i++) {
    Serial.print("Jarak: ");
    Serial.print(bacaJarak());
    Serial.println(" cm");
    delay(1000);
  }
  digitalWrite(pin, LOW);
}

void loop() {
  nyala(MERAH, 5);
  nyala(HIJAU, 5);
  nyala(KUNING, 2);
}
