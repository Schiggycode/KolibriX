const int SENSOR_PIN = A0;
const int LED_PIN    = 3;

const unsigned long SAMPLE_MS = 10;   // 200 Samples/s
const unsigned long MIN_TIME   = 300;  
const unsigned long MAX_RIME  = 2000; 

// ADC Schwellen
const int SCHWELLE = 1000; // Platzhalter


float signal   = 0;     
bool before = LOW;

unsigned long LastBeat = 0;
unsigned long now = 0;

int bpm = 0;

const int AVG_COUNT = 5;   
unsigned long HFQ[AVG_COUNT]; 
int hfqIndex = 0;
int hfqCount = 0;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  signal = analogRead(SENSOR_PIN);
}

void loop() {

  bool now = digitalRead(SENSOR_PIN);

  if (now == HIGH && before == LOW)
   now = millis();

    if (lastbeat != 0) {
      HFQ[hfqIndex] = now - lastbeat;
      hfqIndex = (hfqIndex + 1) % AVG_COUNT;
      if (hfqCount < AVG_COUNT) hfqCount++;

      if(hfqCount == AVG_COUNT)
      {
        for (int idx = 0;idx < AVG_COUNT)
        {
          bpm += HFQ(idx);
        }

        Serial.println(BPM:);
        Serial.println(bpm)
        
      }
      lastheartbeat = now;
    }
}

