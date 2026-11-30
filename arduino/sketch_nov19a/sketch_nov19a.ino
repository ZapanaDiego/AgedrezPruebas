const int EN_PIN  = 8;  // LOW = motores activos | HIGH = motores sueltos/apagados
const int X_STEP  = 2;
const int X_DIR   = 5;
const int Y_STEP  = 3;
const int Y_DIR   = 6;
const int P20_PIN = 12; // SpnEn -> resistencia -> Gate IRFZ44N

void mover(int stepPin, int dirPin, bool sentido, int pasos) {
  digitalWrite(dirPin, sentido ? HIGH : LOW);
  delayMicroseconds(50);
  for (int i = 0; i < pasos; i++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(1500);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(1500);
  }
}

void setup() {
  pinMode(EN_PIN, OUTPUT);
  pinMode(X_STEP, OUTPUT);
  pinMode(X_DIR, OUTPUT);
  pinMode(Y_STEP, OUTPUT);
  pinMode(Y_DIR, OUTPUT);
  pinMode(P20_PIN, OUTPUT);

  digitalWrite(P20_PIN, LOW); // Electroimán apagado al inicio
  digitalWrite(EN_PIN, HIGH); // Motores apagados al inicio
}

void loop() {
  // 1. Activar motores (LOW)
  digitalWrite(EN_PIN, LOW);
  delay(500);

  // 2. Mover X adelante y atrás
  mover(X_STEP, X_DIR, true, 200);
  delay(400);
  mover(X_STEP, X_DIR, false, 200);
  delay(400);

  // 3. Mover Y adelante y atrás
  mover(Y_STEP, Y_DIR, true, 200);
  delay(400);
  mover(Y_STEP, Y_DIR, false, 200);
  delay(400);

  // 4. Encender electroimán 1 segundo y apagar
  digitalWrite(P20_PIN, HIGH);
  delay(1000);
  digitalWrite(P20_PIN, LOW);

  // 5. Soltar motores (HIGH) y esperar 3 segundos antes de repetir
  digitalWrite(EN_PIN, HIGH);
  delay(3000);
}
