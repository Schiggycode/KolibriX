const int SENSOR_PIN = A0;
const int LED_PIN    = 3;

const unsigned long SAMPLE_MS = 10;    // 100 Samples/s
const unsigned long MIN_TIME  = 300;   // max 200 BPM
const unsigned long MAX_TIME  = 2000;  // min 30 BPM

// ADC Schwellen
const int SCHWELLE      = 1000;             // Platzhalter
const int BUFFER        = 20;               // Schellenbuffer
const int SCHWELLE_HIGH = SCHWELLE + BUFFER;
const int SCHWELLE_LOW  = SCHWELLE - BUFFER;


float signal = 0;
bool before  = LOW;

unsigned long lastBeat   = 0;
unsigned long lastSample = 0;

int bpm = 0;

const int AVG_COUNT = 5;
unsigned long HFQ[AVG_COUNT];
int hfqIndex = 0;
int hfqCount = 0;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  signal = analogRead(SENSOR_PIN);
}

void loop() {

  unsigned long now = millis();
  if (now - lastSample < SAMPLE_MS) return;   // min. 30bpm max 200bpm
  lastSample = now;

  // signal = 0.8 * signal + 0.2 * analogRead(SENSOR_PIN);  // filter

  // Digitaler-Schmitttrigger
  bool state = before;
  if (signal > SCHWELLE_HIGH)     state = HIGH;
  else if (signal < SCHWELLE_LOW) state = LOW;

  digitalWrite(LED_PIN, state); // LED zeigt schläge an

  if (state == HIGH && before == LOW) {

    unsigned long dt = now - lastBeat; // downtime zwischen lezten zwei schlägen

    if (lastBeat != 0 && dt >= MIN_TIME && dt <= MAX_TIME) {
      HFQ[hfqIndex] = dt;
      hfqIndex = (hfqIndex + 1) % AVG_COUNT;
      if (hfqCount < AVG_COUNT) hfqCount++;

      if (hfqCount == AVG_COUNT)
      {
        unsigned long sum = 0;
        for (int idx = 0; idx < AVG_COUNT; idx++)
        {
          sum += HFQ[idx]; 
        }

        bpm = 60000UL / (sum / AVG_COUNT); //durschnittliche hertzfreqenz von den letzten 5 schlägen
        Serial.println(bpm);
      }
    }

    if (dt >= MIN_TIME) lastBeat = now;  // Prellen ignorieren
  }

  before = state;
}
