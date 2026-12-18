#define ECG_PIN 34     // Analog pin to read ECG
#define LO_PLUS 32     // Lead-off detection pin
#define LO_MINUS 33

void setup() {
  Serial.begin(115200);       // For Serial Plotter
  pinMode(LO_PLUS, INPUT);
  pinMode(LO_MINUS, INPUT);
}

void loop() {
  int ecgValue = analogRead(ECG_PIN); // Read ECG analog value

  // Optional: check lead-off detection
  if (digitalRead(LO_PLUS) == 1 || digitalRead(LO_MINUS) == 1) {
    Serial.println(0); // Electrodes not connected properly
  } else {
    Serial.println(ecgValue); // Output ECG value
  }

  delay(10); // Adjust sampling delay (~200 Hz sampling rate)
}
