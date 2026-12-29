
#include <HC_SR04.h>
#include "SR04.h"
#include <LiquidCrystal.h>
//Button Pin
#define Button 27

//LED Pins
//Red Goal LEDS
#define Blue 2
#define Green 3
#define Red 4
//Blue Goal LEDS
#define Blue_2 7
#define Green_2 8
#define Red_2 9
//Buzzer Pin and Notes
#define Buzzer 26
#define Cnote 523
#define Enote 659
#define Gnote 784

//Blue Sensor
#define Blue_Trig_Pin 5
#define Blue_Echo_Pin 22
SR04 bluesr04 = SR04(Blue_Echo_Pin, Blue_Trig_Pin);
//Red Sensor
#define Red_Trig_Pin 6
#define Red_Echo_Pin 23
SR04 redsr04 = SR04(Red_Echo_Pin, Red_Trig_Pin);
LiquidCrystal lcd(24,25,10,11,12,13);
//setting the distance for ball detection
int redgoaldistance = 6; //****Change after putting everything together****
int bluegoaldistance = 6;
//reset score
int BlueScore = 0;
int RedScore = 0;
//Blinking Settings
int blinkdelay = 100; //LED blinking delay
int blinktimes = 4; //Ammount of times you want lights to flash
//Timer
unsigned long startTime;
unsigned long currentTime;
//LED Functions 
//Main LED Input
void LEDPrint(int r_1, int g_1, int b_1, int r_2, int g_2, int b_2){
  analogWrite(Red,r_1);
  analogWrite(Green,g_1);
  analogWrite(Blue,b_1);
  analogWrite(Red_2,r_2);
  analogWrite(Blue_2,b_2);
  analogWrite(Green_2,g_2);
}
//Turn LEDs Off
void LEDOff(){
  Serial.println("LED OFF");
  LEDPrint(0,0,0,0,0,0);
}
//Rainbow Effect LEDs until Button Pressed 
void NotStartedLED() {
  Serial.println("LED NOT STARTED");
  static int redValue = 255;
  static int greenValue = 0;
  static int blueValue = 0;
  static int state = 0;
  static unsigned long previousMillis = 0;
  const int delayTime = 10; // Adjust this value to control the fading speed
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= delayTime) {
    previousMillis = currentMillis;
    switch (state) {
      case 0:
        redValue -= 1;
        greenValue += 1;
        LEDPrint(redValue, greenValue, blueValue, redValue, greenValue, blueValue);
        if (redValue == 0 && greenValue == 255) {
          state = 1;
        }
        break;
      case 1:
        greenValue -= 1;
        blueValue += 1;
        LEDPrint(redValue, greenValue, blueValue, redValue, greenValue, blueValue);
        if (greenValue == 0 && blueValue == 255) {
          state = 2;
        }
        break;
      case 2:
        blueValue -= 1;
        redValue += 1;
        LEDPrint(redValue, greenValue, blueValue, redValue, greenValue, blueValue);
        if (blueValue == 0 && redValue == 255) {
          state = 0;
        }
        break;
      default:
        state = 0;
        break;
    }
  }
}
//Game Started LEDs
void StartedLED(){
  Serial.println("LED STARTED");
  LEDPrint(255,0,0,0,0,255);
}
//Red Scores LEDs
void RedGoalLED(){
  Serial.println("RED GOAL LEDs");
  for(int i = 0; i <= 4; i++){
    LEDPrint(255,0,0,255,0,0);
    delay(100);
    LEDPrint(255,0,0,255,255,255);
    delay(100);
  }
}
//Blue Scores LEDs
void BlueGoalLED(){
  Serial.println("BLUE GOAL LEDs");
  for (int i = 0; i <= 4; i++){
    LEDPrint(0,0,255,0,0,255);
    delay(100);
    LEDPrint(255,255,255,0,0,255);
    delay(100);
  }
  
}
//Game Finished LEDs 
void GameFinishedLEDs(){
  if (BlueScore > RedScore){
    Serial.println("GAME FINISHED BLUE LED");
    for (int i = 0; i <= 4; i++){
      LEDPrint(0,0,255,0,0,255);
      delay(100);
      LEDPrint(255,255,255,255,255,255);
      delay(100);
    }
  }
  if (BlueScore < RedScore){
    Serial.println("GAME FINISHED RED LED");
    for(int i = 0; i <= 4; i++){
      LEDPrint(255,0,0,255,0,0);
      delay(100);
      LEDPrint(255,255,255,255,255,255);
      delay(100);
    }
  }
  if (BlueScore = RedScore){
    Serial.println("GAME FINISHED TIE LED");
    for(int i = 0; i <= 4; i++){
      LEDPrint(255,255,255,255,255,255);
      delay(100);
      LEDOff();
      delay(100);
    }
  }
}

//Goal Functions
//Red Goal Function
void RedsGoal(){
  RedScore += 1; //score added
  RedGoalLED(); //leds red
  tone(Buzzer,Gnote,400);
  StartedLED();
}
//Blue Goal Function
void BluesGoal(){
  Serial.println("BLUE GOAL");
  BlueScore += 1; //score added 
  BlueGoalLED(); //leds blue
  tone(Buzzer,Cnote,400);
  StartedLED();
}


void setup() {
  // put your setup code here, to run once:
    Serial.begin(9600); //Clock Speed
  //LED Pin Mapping
  pinMode(Red,OUTPUT);
  pinMode(Blue,OUTPUT);
  pinMode(Green,OUTPUT);
  pinMode(Red_2,OUTPUT);
  pinMode(Blue_2,OUTPUT);
  pinMode(Green_2,OUTPUT);
  //Button PinMapping
  pinMode(Button,INPUT_PULLUP);
  //LCD Pin Mapping
  lcd.begin(16,2);
  lcd.noCursor();
  Serial.println("POWER ON"); //Monitor
  lcd.print("Power On");
  
  //Bootup tone
  tone(Buzzer, Cnote, 100);
  delay(150);
  tone(Buzzer, Cnote, 100);
  delay(1000);
  lcd.clear();
}
void loop() {
  // put your main code here, to run repeatedly:
  //Reset Score
  BlueScore = 0;
  RedScore = 0;

  lcd.print("Press Button To Start");
  NotStartedLED();
  //Wait for button to be pressed to start game
  while(digitalRead(Button) == High) {
    NotStartedLED();
  }
  lcd.clear();
  //Game Started 
  Serial.println("Game Started");
  delay(3000);
  lcd.clear();
  //Buzzer Beeps Melody To Signal That The Game Started 
  tone(Buzzer,Cnote,250);
  delay(100);
  tone(Buzzer,Enote,250);
  delay(100);
  tone(Buzzer,Gnote,250);
  //Gamestarted LEDS
  StartedLED();

  //Start Game Clock aka timer code
  long int elapsedTime = 0;            //Sets elapsed time to 0 
  long int timerLength = 180000;       //Sets Timer Length
  startTime = millis();           //initialize start time
  while (elapsedTime < timerLength){
    currentTime = millis();                 //Grabs current time
    elapsedTime = currentTime - startTime;  //Grabs the time since started
    
    //Goal Detection 
    if (redsr04.Distance() < redgoaldistance){
      BluesGoal();
      delay(4000);// delay so people have time to grab the ball from the goal
    }
    if (bluesr04.Distance() < bluegoaldistance){
      RedsGoal();
      delay(4000); // delay so people have time to grab the ball from the goal
    }
    //Timer code continued 
    long int timerms = timerLength - elapsedTime; //Grabs time left
    long int timersec = timerms / 1000; //converts ms to sec
    lcd.setCursor(0,6);
    lcd.print(timersec);    
    lcd.print("s");
    lcd.setCursor(1,0);
    lcd.print("Blue ");
    lcd.print(BlueScore);
    lcd.setCursor(1,9);
    lcd.print("Red ");
    lcd.print(RedScore);
  }
//Game Ends Code:

  if (BlueScore > RedScore){
    lcd.clear();
    lcd.print("***Blue Wins!***");
    lcd.setCursor(1,0);
    lcd.print("Score: ");
    lcd.print(BlueScore);
    lcd.print(" - ");
    lcd.print(RedScore);
    GameFinishedLEDs();
    delay(7000);
  }
  if (BlueScore < RedScore){
    lcd.clear();
    lcd.print("***Red Wins!****");
    lcd.setCursor(1,0);
    lcd.print("Score: ");
    lcd.print(BlueScore);
    lcd.print(" - ");
    lcd.print(RedScore);
    GameFinishedLEDs();
    delay(7000);   
  }
}
