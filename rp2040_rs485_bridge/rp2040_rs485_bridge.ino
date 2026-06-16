#define RS485_TX_PIN 0
#define RS485_RX_PIN 1
#define RS485_DIR_PIN 2

#define RS485_BAUD 9600

void setup() {
  pinMode(RS485_DIR_PIN, OUTPUT);
  digitalWrite(RS485_DIR_PIN, LOW); // ricezione

  Serial.begin(115200);
  delay(1000);

  // Con il core Arduino mbed per Pico, Serial1 e' gia' su GP0/GP1.
  Serial1.begin(RS485_BAUD);

  Serial.println("RP2040 USB-RS485 bridge pronto");
  Serial.println("RS485: 9600 8N1");
}

void loop() {
  if (Serial.available()) {
    digitalWrite(RS485_DIR_PIN, HIGH); // trasmissione
    delayMicroseconds(100);

    while (Serial.available()) {
      Serial1.write(Serial.read());
    }

    Serial1.flush();
    delayMicroseconds(1000);
    digitalWrite(RS485_DIR_PIN, LOW); // ricezione
  }

  while (Serial1.available()) {
    Serial.write(Serial1.read());
  }
}
