/*
 * Galvanic Skin Response (GSR) Stress Monitor
 * -------------------------------------------
 * Converts the Grove GSR reading to skin conductance (uS), learns a
 * 60 s resting baseline, separates the slow tonic level from fast
 * phasic skin-conductance responses (SCRs), and uses the SCR rate per
 * minute plus the tonic rise above baseline as an arousal index shown
 * on an RGB LED (green -> amber -> red).
 * Educational prototype - not a medical device.
 * Author: Gudipudi Sravan Kumar | MIT License
 */
const uint8_t PIN_GSR = A0, LED_R = 9, LED_G = 10, LED_B = 11;
const float SCR_RISE_US = 0.05;                // minimum phasic rise
const unsigned long BASELINE_MS = 60000;

float tonic = 0, base = 0, last = 0, troughVal = 0;
bool baselineDone = false, climbing = false;
unsigned long startMs, scrTimes[20]; uint8_t scrHead = 0;

float conductanceUS(int adc) {
  // Seeed Grove GSR: R_skin = ((1024 + 2*adc) * 10000) / (512 - adc)  [ohm]
  if (adc >= 511) adc = 510;
  float r = ((1024.0 + 2.0 * adc) * 10000.0) / (512.0 - adc);
  return 1e6 / r;
}

uint8_t scrPerMinute() {
  uint8_t n = 0;
  for (uint8_t i = 0; i < 20; i++) if (scrTimes[i] && millis() - scrTimes[i] < 60000) n++;
  return n;
}

void setColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(LED_R, r); analogWrite(LED_G, g); analogWrite(LED_B, b);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_R, OUTPUT); pinMode(LED_G, OUTPUT); pinMode(LED_B, OUTPUT);
  setColor(0, 0, 60);                          // blue = learning baseline
  startMs = millis();
  float c = 0;
  for (uint8_t i = 0; i < 20; i++) { c += conductanceUS(analogRead(PIN_GSR)); delay(5); }
  tonic = last = troughVal = c / 20;
  Serial.println(F("time_ms,sc_us,tonic_us,scr_per_min,index"));
}

void loop() {
  static unsigned long t = 0;
  if (millis() - t < 100) return;              // 10 Hz
  t = millis();
  long acc = 0;
  for (uint8_t i = 0; i < 8; i++) acc += analogRead(PIN_GSR);
  float sc = conductanceUS(acc / 8);
  tonic += 0.01 * (sc - tonic);                // ~10 s time constant

  // phasic SCR detection: trough-to-peak rise larger than threshold
  if (sc > last) {
    if (!climbing) { climbing = true; troughVal = last; }
  } else if (climbing) {
    climbing = false;
    if (last - troughVal > SCR_RISE_US) { scrTimes[scrHead] = millis(); scrHead = (scrHead + 1) % 20; }
  }
  last = sc;

  if (!baselineDone) {
    if (millis() - startMs > BASELINE_MS) { base = tonic; baselineDone = true; }
    return;
  }
  uint8_t rate = scrPerMinute();
  float rise = max(0.0, (tonic - base) / max(base, 0.1));       // fractional tonic rise
  float index = constrain(rate * 8 + rise * 100, 0, 100);       // 0-100 arousal index
  if (index < 35) setColor(0, 180, 0);
  else if (index < 70) setColor(200, 90, 0);
  else setColor(220, 0, 0);

  Serial.print(millis()); Serial.print(','); Serial.print(sc, 3); Serial.print(',');
  Serial.print(tonic, 3); Serial.print(','); Serial.print(rate); Serial.print(',');
  Serial.println(index, 0);
}
