const int MERAH = 25, KUNING = 26, HIJAU = 27;

void setup() {
  pinMode(MERAH, OUTPUT);
  pinMode(KUNING, OUTPUT);
  pinMode(HIJAU, OUTPUT);
}

void nyala(int pin, int lama) {
  digitalWrite(pin, HIGH);
  delay(lama);
  digitalWrite(pin, LOW);
}

void loop() {
  nyala(MERAH, 5000);
  nyala(HIJAU, 5000);
  nyala(KUNING, 2000);
}
