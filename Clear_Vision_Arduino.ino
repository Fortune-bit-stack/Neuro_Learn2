// CLEAR VISION - FINAL VERSION

const int BUTTON_SELECT = 2;
const int BUTTON_RETRY  = 3;
const int BUTTON_RESET  = 4;

const int LED_GREEN  = 6;
const int LED_RED    = 7;
const int LED_YELLOW = 8;
const int BUZZER     = 9;

int currentStep = 1;
int attempts = 0;
int score = 0;

const int MAX_STEPS = 6;

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_SELECT, INPUT_PULLUP);
  pinMode(BUTTON_RETRY,  INPUT_PULLUP);
  pinMode(BUTTON_RESET,  INPUT_PULLUP);

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  sendAI("Clear Vision Ready 🚀");
}

void loop() {
  if (digitalRead(BUTTON_SELECT) == LOW) {
    handleAttempt();
    delay(300);
  }

  if (digitalRead(BUTTON_RETRY) == LOW) {
    handleRetry();
    delay(300);
  }

  if (digitalRead(BUTTON_RESET) == LOW) {
    resetGame();
    delay(300);
  }
}

void handleAttempt() {
  digitalWrite(LED_YELLOW, HIGH);
  tone(BUZZER, 1000, 200);
  delay(200);
  digitalWrite(LED_YELLOW, LOW);

  success(); // for now (you can later add real validation)
}

void success() {
  digitalWrite(LED_GREEN, HIGH);
  tone(BUZZER, 1500, 200);
  delay(200);
  digitalWrite(LED_GREEN, LOW);

  score += 10;
  currentStep++;

  if (currentStep > MAX_STEPS) {
    winGame();
  } else {
    sendAI("✅ Correct! Next step");
    sendGame();
  }
}

void winGame() {
  score += 50;
  sendAI("🎉 PERFECT SCORE!");

  for(int i=0;i<5;i++){
    digitalWrite(LED_GREEN, HIGH);
    tone(BUZZER, 1200, 200);
    delay(200);
    digitalWrite(LED_GREEN, LOW);
    delay(200);
  }

  delay(1000);
  resetGame();
}

void fail() {
  digitalWrite(LED_RED, HIGH);
  tone(BUZZER, 400, 300);
  delay(300);
  digitalWrite(LED_RED, LOW);

  sendAI("❌ Try again!");
  sendGame();
}

void handleRetry() {
  fail();
}

void resetGame() {
  currentStep = 1;
  attempts = 0;
  sendAI("🔄 Restarted - Begin again!");
  sendGame();
}

void sendAI(String msg) {
  Serial.print("AI|");
  Serial.println(msg);
}

void sendGame() {
  Serial.print("GAME|2|");
  Serial.print(currentStep);
  Serial.print("|");
  Serial.print(score);
  Serial.println();
}