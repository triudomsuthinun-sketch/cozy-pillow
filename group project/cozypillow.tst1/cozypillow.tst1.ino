// **** โค้ดจำลองการกดปุ่มแต่ละครั้ง ทั้งหมดสามระดับที่จะเป็นระดับของความร้อน ซึ่งจะมี LED 3 สีแสดง ระดับความร้อนแต่ละระดับ ****
// dont forget to check if the RBG led is common cathode or common anode
// this one is a common anode cause the COM need to connect with 3.3V so the led works.
#define LED_R 1
#define LED_G 2
#define LED_B 3
#define BUTTON 4

//int heatlvl = 0;[โค้ดที่เกี่ยวข้องกับแผ่นทำความร้อน]
int lvl = 0;
int lastButtonState = HIGH; //สถานะก่อนกดปุ่ม
unsigned long lastDebounceTime = 0; //เก็บค่าเวลาล่าสุดที่กดปุ่ม
//const unsigned long debounceDelay = 200; // ป้องกันสัญญาณปุมเด้ง 500 ms

//ปุ่มเด้งคือการที่บอร์ดเข้าใจผิดว่าเรากดปุ่มรัวๆๆๆ ทั้งที่กดปุ่มแค่ครั้งเดียว

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  
  digitalWrite(LED_R, HIGH);
  digitalWrite(LED_G, HIGH);
  digitalWrite(LED_B, HIGH);

  updHeatnLED(0);

}

void loop() {
  //int reading = digitalRead(BUTTON); [โค้ดที่เกี่ยวข้องกับแผ่นทำความร้อน]
  int reading = digitalRead(BUTTON); //bool : true/false, int: numbers

  if(reading == LOW && lastButtonState == HIGH) {
    if (millis() - lastDebounceTime > 350){
      lvl++;
      if(lvl>3){
      lvl = 0;
    }
    //lastDebounceTime = millis(); [โค้ดที่เกี่ยวข้องกับแผ่นทำความร้อน]

    //ระดับความร้อนจะมีทั้งหมดอยู่สามระดับ [โค้ดที่เกี่ยวข้องกับแผ่นทำความร้อน]
    //heatlvl++;
    //if(heatlvl>3){
      //heatlvl = 0;
    updHeatnLED(lvl);
    lastDebounceTime = millis();
    }
}
    lastButtonState = reading;
}

void updHeatnLED(int lvl){
    if(lvl == 0){
      digitalWrite(LED_R, HIGH);
      digitalWrite(LED_G, HIGH);
      digitalWrite(LED_B, HIGH);
      setRGB(255,255,255); //no light
    }
    else if(lvl == 1){
      setRGB(255,255,0); //blue
    }
    else if(lvl == 2){
      setRGB(255,0,255); //green
    }
    else if(lvl == 3){
      setRGB(0,200,255); //orange
    }
  }

  void setRGB(int r, int g, int b){
    analogWrite(LED_R, r);
    analogWrite(LED_G, g);
    analogWrite(LED_B, b);
  }

// ========================================================================

  // link จำลอง code : https://wokwi.com/projects/485035304789613569 //

// ========================================================================
