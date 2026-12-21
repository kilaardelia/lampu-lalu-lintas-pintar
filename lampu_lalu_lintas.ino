// Commit 4: hitung mundur di Serial Monitor
const int MERAH = 25, KUNING = 26, HIJAU = 27;
const int TRIG = 5, ECHO = 18;
const int BATAS_ANTREAN = 15;  // cm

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
  String warna = "KUNING";
  if (pin == MERAH) warna = "MERAH";
  if (pin == HIJAU) warna = "HIJAU";

  digitalWrite(pin, HIGH);
  for (int sisa = detik; sisa > 0; sisa--) {
    Serial.print(warna);
    Serial.print(" - sisa ");
    Serial.print(sisa);
    Serial.print(" detik | jarak ");
    Serial.print(bacaJarak());
    Serial.println(" cm");
    delay(1000);
  }
  digitalWrite(pin, LOW);
}

bool adaAntrean() {
  long jarak = bacaJarak();
  return jarak > 2 && jarak <= BATAS_ANTREAN;
}

void loop() {
  nyala(MERAH, 5);

  int lamaHijau = 5;
  if (adaAntrean()) {
    lamaHijau = 10;
    Serial.println("Ada antrean, hijau 10 detik");
  } else {
    Serial.println("Sepi, hijau 5 detik");
  }

  nyala(HIJAU, lamaHijau);
  nyala(KUNING, 2);
}
