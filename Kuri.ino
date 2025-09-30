#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
//#include <math.h>

#define SCREEN_WIDTH 128 // OLED width,  in pixels
#define SCREEN_HEIGHT 64 // OLED height, in pixels

const unsigned char PROGMEM d20[] = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x07, 0xc0, 0x00, 0x00, 0x19, 0x30, 0x00, 0x00, 0x21, 0x08, 0x00, 0x00, 0xc7, 0xc6, 0x00, 
	0x03, 0x3a, 0xb9, 0x80, 0x0c, 0xc4, 0x46, 0x60, 0x1f, 0x04, 0x41, 0xf0, 0x18, 0x08, 0x20, 0x30, 
	0x18, 0x10, 0x10, 0x30, 0x18, 0x10, 0x10, 0x30, 0x14, 0x20, 0x08, 0x50, 0x14, 0x40, 0x04, 0x50, 
	0x14, 0x40, 0x04, 0x50, 0x14, 0x80, 0x02, 0x50, 0x14, 0x80, 0x02, 0x50, 0x12, 0x80, 0x02, 0x90, 
	0x13, 0x00, 0x01, 0x90, 0x12, 0x00, 0x00, 0x90, 0x13, 0xff, 0xff, 0x90, 0x16, 0x80, 0x02, 0xd0, 
	0x1c, 0x40, 0x04, 0x70, 0x18, 0x20, 0x08, 0x30, 0x06, 0x10, 0x10, 0xc0, 0x01, 0x88, 0x23, 0x00, 
	0x00, 0x44, 0x44, 0x00, 0x00, 0x32, 0x98, 0x00, 0x00, 0x0d, 0x60, 0x00, 0x00, 0x03, 0x80, 0x00};

const unsigned char d12[] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x01, 0x00, 0x00, 0x00, 0x06, 0xc0, 0x00, 0x00, 0x18, 0x30, 0x00, 0x00, 0x20, 0x08, 0x00, 
	0x00, 0x40, 0x04, 0x00, 0x00, 0xa0, 0x0a, 0x00, 0x01, 0x1f, 0xf1, 0x00, 0x01, 0x10, 0x11, 0x00, 
	0x01, 0x20, 0x09, 0x00, 0x01, 0x20, 0x09, 0x00, 0x01, 0x20, 0x09, 0x00, 0x01, 0x20, 0x09, 0x00, 
	0x01, 0x10, 0x11, 0x00, 0x01, 0x28, 0x29, 0x00, 0x01, 0x44, 0x45, 0x00, 0x00, 0x83, 0x82, 0x00, 
	0x00, 0x41, 0x04, 0x00, 0x00, 0x21, 0x08, 0x00, 0x00, 0x19, 0x30, 0x00, 0x00, 0x07, 0xc0, 0x00
};
const unsigned char d10[] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x80, 0x00, 
	0x00, 0x06, 0xc0, 0x00, 0x00, 0x0c, 0x60, 0x00, 0x00, 0x14, 0x50, 0x00, 0x00, 0x28, 0x28, 0x00, 
	0x00, 0x48, 0x24, 0x00, 0x00, 0x90, 0x12, 0x00, 0x00, 0x90, 0x12, 0x00, 0x00, 0xe0, 0x0e, 0x00, 
	0x00, 0x90, 0x12, 0x00, 0x00, 0x48, 0x24, 0x00, 0x00, 0x24, 0x48, 0x00, 0x00, 0x13, 0x90, 0x00, 
	0x00, 0x09, 0x20, 0x00, 0x00, 0x05, 0x40, 0x00, 0x00, 0x03, 0x80, 0x00, 0x00, 0x01, 0x00, 0x00
};
const unsigned char d8 [] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x03, 0x80, 0x00, 0x00, 0x05, 0x40, 0x00, 
	0x00, 0x09, 0x20, 0x00, 0x00, 0x11, 0x10, 0x00, 0x00, 0x21, 0x08, 0x00, 0x00, 0x41, 0x04, 0x00, 
	0x00, 0x81, 0x02, 0x00, 0x01, 0xc1, 0x07, 0x00, 0x02, 0x39, 0x38, 0x80, 0x01, 0x06, 0xc1, 0x00, 
	0x00, 0x81, 0x02, 0x00, 0x00, 0x41, 0x04, 0x00, 0x00, 0x21, 0x08, 0x00, 0x00, 0x11, 0x10, 0x00, 
	0x00, 0x09, 0x20, 0x00, 0x00, 0x05, 0x40, 0x00, 0x00, 0x03, 0x80, 0x00, 0x00, 0x01, 0x00, 0x00
};
const unsigned char d6 [] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xff, 0xe0, 0x00, 0x02, 0x00, 0x30, 0x00, 
	0x04, 0x00, 0x50, 0x00, 0x08, 0x00, 0x88, 0x00, 0x10, 0x01, 0x08, 0x00, 0x20, 0x02, 0x08, 0x00, 
	0x40, 0x04, 0x04, 0x00, 0x7f, 0xf8, 0x04, 0x00, 0x40, 0x08, 0x02, 0x00, 0x40, 0x08, 0x02, 0x00, 
	0x40, 0x08, 0x02, 0x00, 0x20, 0x04, 0x04, 0x00, 0x20, 0x04, 0x08, 0x00, 0x10, 0x02, 0x10, 0x00, 
	0x10, 0x02, 0x20, 0x00, 0x10, 0x02, 0x40, 0x00, 0x08, 0x01, 0x80, 0x00, 0x0f, 0xff, 0x00, 0x00
};
const unsigned char d4 [] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x03, 0x80, 0x00, 0x00, 0x05, 0x40, 0x00, 0x00, 0x09, 0x20, 0x00, 0x00, 0x09, 0x20, 0x00, 
	0x00, 0x11, 0x10, 0x00, 0x00, 0x21, 0x08, 0x00, 0x00, 0x20, 0x88, 0x00, 0x00, 0x40, 0x84, 0x00, 
	0x00, 0x80, 0x82, 0x00, 0x00, 0x80, 0x82, 0x00, 0x01, 0x00, 0x81, 0x00, 0x02, 0x00, 0x80, 0x80, 
	0x02, 0x00, 0x40, 0x80, 0x04, 0x00, 0x40, 0x40, 0x04, 0x00, 0x40, 0x40, 0x03, 0x00, 0x40, 0x40, 
	0x00, 0xc0, 0x41, 0x80, 0x00, 0x30, 0x26, 0x00, 0x00, 0x0c, 0x38, 0x00, 0x00, 0x03, 0xe0, 0x00
};


Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
// Create an instance of the character
// Logic----------------------------
int buttonPins[3] = {2,3,4};
int currentState[3];
int lastState[3] = {HIGH,HIGH,HIGH};
int diceValues[6]= {4,6,8,10,12,20};
int diceState = 5; // 0= d4, 1= d6, 2= d8, 3= d10, 4= d12, 5=20
int gameState = 0; //0= select dice, 1= select bonus, 2= status, 3= roll calc, 4= roll animation, 5= bonus animation, 6= total animation, 7= reset.
//Dice Animation -------------------------
int bobCounter = 0;       // advances every frame
int bobAmplitude = 4;     // how many pixels up/down
float bobFrequency = 0.15; 
// Dice Bonus & Status  ------------------------------ (reset all to Zero)
int rollMod = 0; // -1 disadvantage 0 none 1 advantage
int bonusMod= 0;
//Roll Calcullation-------------------------- (reset all to zero)
int rolledValueOne=0;
int rolledValueTwo=0;
int totRollOne = 0;
int totRollTwo = 0;
int finalRoll = 0;
// Roll Animation 
int ranRoll =0; //used for display (reset to zero)
int identyRoll = 0;

void drawBobbingBitmap(int x, int yBase, const unsigned char* bitmap, int w, int h, int frame) {
  int yOffset = sin(frame * bobFrequency) * bobAmplitude; // compute vertical bob
  oled.drawBitmap(x, yBase + yOffset, bitmap, w, h, WHITE);
}

void updateControls(){
  switch (gameState){
    case 0:
      for (int i=0; i<3; i++){
          currentState[i] = digitalRead(buttonPins[i]);


          if (lastState[i]== HIGH && currentState[i]==LOW) {
            if (i==0&& diceState!=0){
            diceState = diceState -1;

            } else if (i==1){
            gameState ++;
            } else if (i==2&& diceState!=5){
              diceState++;
            }
            
          

          }
          lastState[i] = currentState[i];
        }
        delay(20);
    break;

    case 1:
      for (int i=0; i<3; i++){
            currentState[i] = digitalRead(buttonPins[i]);


            if (lastState[i]== HIGH && currentState[i]==LOW) {
              if (i==0){
                if (bonusMod>-99){
                bonusMod--;
                }
              } else if (i==1){
              gameState++;
              } else if (i==2){
                if (bonusMod<99){
                bonusMod++;
                }
              }
              
            

            }
            lastState[i] = currentState[i];
          }
          delay(20);
    break;
    case 2:
      for (int i=0; i<3; i++){
              currentState[i] = digitalRead(buttonPins[i]);


              if (lastState[i]== HIGH && currentState[i]==LOW) {
                if (i==0){
                  if (rollMod >-1){
                    rollMod--;
                  }
                } else if (i==1){
                  gameState++;
                } else if (i==2){
                  if (rollMod <1){
                    rollMod++;
                  }
                }
                
              

              }
              lastState[i] = currentState[i];
            }
            delay(20);
    break;
    case 3:
      switch (rollMod){
        case 0:
          rolledValueOne=random(1,diceValues[diceState]+1);
          finalRoll = rolledValueOne + bonusMod;
          Serial.println(finalRoll);
          gameState=4;
        break;
        case 1:
          rolledValueOne= random(1,diceValues[diceState]+1);
          totRollOne = rolledValueOne + bonusMod;
          rolledValueTwo= random(1,diceValues[diceState]+1);
          totRollTwo = rolledValueTwo + bonusMod;
          if (totRollTwo<totRollOne){
            finalRoll = totRollOne;
          } else {
            finalRoll = totRollTwo;
          }
          Serial.println(totRollOne);
          Serial.println(totRollTwo);
          Serial.println(finalRoll);
          gameState=4;
        break;
        case -1:
          rolledValueOne= random(1,diceValues[diceState]+1);
          totRollOne = rolledValueOne + bonusMod;
          rolledValueTwo= random(1,diceValues[diceState]+1);
          totRollTwo = rolledValueTwo + bonusMod;
          if (totRollTwo<totRollOne){
            finalRoll = totRollTwo;
          } else {
            finalRoll = totRollOne;
          }
          Serial.println(totRollOne);
          Serial.println(totRollTwo);
          Serial.println(finalRoll);

          gameState=4;
        break;
      }

    break;
    case 4: 
    switch (rollMod){
          case 0:
          break;
          case 1:
          break;
          case -1:
          break;
          }
    break;
  }
  // animation 
}
void drawUI(){
  switch (gameState){
    case 0: // Dice Select
      oled.setTextSize(2);
      oled.setCursor(110, 27); 
      oled.println(">"); 
      oled.setCursor(5, 27);  
      oled.println("<");  
      oled.setTextSize(1);         
      oled.setTextColor(WHITE);
      oled.setCursor(26, 0); 
      oled.println("Select a dice");

      oled.setCursor(60, 57);   
      switch (diceState){
        
        case 0:
        oled.println("d4");
        drawBobbingBitmap(52, 10, d4, 32, 32, bobCounter);
        break;
        case 1:
        oled.println("d6");
        drawBobbingBitmap(56, 10, d6, 32, 32, bobCounter);
        break;
        case 2:
        oled.println("d8");
        drawBobbingBitmap(52, 10, d8, 32, 32, bobCounter);
        break;
        case 3:
        //oled.setCursor(54, 57); 
        oled.println("d10");
        drawBobbingBitmap(52, 10, d10, 32, 32, bobCounter);
        break;
        case 4:
        //oled.setCursor(54, 57); 
        oled.println("d12");
        drawBobbingBitmap(52, 10, d12, 32, 32, bobCounter);
        break;
        case 5:
        //oled.setCursor(54, 57); 
        oled.println("d20");
          
        drawBobbingBitmap(52, 15, d20, 32, 32, bobCounter);
        break;
      }
    break;
    case 1: //roll bonus
      oled.setTextSize(2);
      oled.setCursor(110, 27); 
      oled.println(">"); 
      oled.setCursor(5, 27);  
      oled.println("<");            
      oled.setTextSize(1);          
      oled.setTextColor(WHITE);
      oled.setCursor(23, 0); 
      oled.println("Add roll bonus");
      switch (bonusMod) {
        case 10 ... 99:
        oled.setTextSize(2);  
        oled.setTextColor(WHITE);
        oled.setCursor(54, 30); 
        oled.println(bonusMod);
        oled.setCursor(42, 30); 
        oled.println("+");
        break;
        case -9 ... -1:
        oled.setTextSize(2);  
        oled.setTextColor(WHITE);
        oled.setCursor(48, 30); 
        oled.println(bonusMod);
        break;
        case -99 ... -10:
        oled.setTextSize(2);  
        oled.setTextColor(WHITE);
        oled.setCursor(43, 30); 
        oled.println(bonusMod);
        break;
        case 0 ... 9:
        oled.setTextSize(2);  
        oled.setTextColor(WHITE);
        oled.setCursor(60, 30); 
        oled.println(bonusMod);
        oled.setCursor(48, 30); 
        oled.println("+");
        break;
      }
    break;
    case 2: //State roll
      oled.setTextSize(2);
      oled.setCursor(110, 27); 
      oled.println(">"); 
      oled.setCursor(5, 27);  
      oled.println("<");            
      oled.setTextSize(1); 
      oled.setCursor(5, 0); 
      oled.println("Choose roll modifier");
      switch (rollMod){
        case 0:
        oled.setCursor(52, 30);
        oled.println("None");
        break;
        case 1:
        oled.setCursor(40, 30);
        oled.println("Advantage");
        break;
        case -1:
        oled.setCursor(35, 30);
        oled.println("Diadvantage");
        break;
      }
    break;
    case 4: //random roll animation
      
      switch (rollMod){
          case 0:
            for (int i = 1; i<=20;i++){
              oled.setTextSize(1);
              oled.setCursor(40,0);
              oled.println("Rolling...");
              oled.setTextSize(2);
              ranRoll = random(1,diceValues[diceState]+1);
                delay(25);
                if (ranRoll <=9){
                  oled.setCursor(60,20);
                  oled.println(ranRoll);
                } else {
                  oled.setCursor(54,20);
                  oled.println(ranRoll);
                }
              oled.display();
              oled.clearDisplay();
            }
            gameState++;
            
          
          break;
          case 1:
            for (int i = 1; i<=20;i++){
                oled.setTextSize(1);
                oled.setCursor(40,0);
                oled.println("Rolling...");
                oled.setTextSize(2);
                ranRoll = random(1,diceValues[diceState]+1);
                  delay(25);
                  if (ranRoll <=9){
                    oled.setCursor(30,20);
                    oled.println(ranRoll);
                  } else {
                    oled.setCursor(24,20);
                    oled.println(ranRoll);
                  }
                ranRoll = random(1,diceValues[diceState]+1);
                  if (ranRoll <=9){
                    oled.setCursor(90,20);
                    oled.println(ranRoll);
                  } else {
                    oled.setCursor(84,20);
                    oled.println(ranRoll);
                  }
                oled.display();
                oled.clearDisplay();
              }
              gameState++;
          break;
          case -1:
          for (int i = 1; i<=20;i++){
                oled.setTextSize(1);
                oled.setCursor(40,0);
                oled.println("Rolling...");
                oled.setTextSize(2);
                ranRoll = random(1,diceValues[diceState]+1);
                  delay(25);
                  if (ranRoll <=9){
                    oled.setCursor(30,20);
                    oled.println(ranRoll);
                  } else {
                    oled.setCursor(24,20);
                    oled.println(ranRoll);
                  }
                ranRoll = random(1,diceValues[diceState]+1);
                  if (ranRoll <=9){
                    oled.setCursor(90,20);
                    oled.println(ranRoll);
                  } else {
                    oled.setCursor(84,20);
                    oled.println(ranRoll);
                  }
                oled.display();
                oled.clearDisplay();
              }
              gameState++;
          break;
          }

    break;
    case 5: //Nat 20 or Nat 1 animation
      //rolledValueOne =5;
      switch (rollMod){
            case 0:
                if (rolledValueOne <=9&& rolledValueOne !=1){
                      oled.setTextSize(1);
                      oled.setCursor(30,0);
                      oled.println("Rolled Value");
                      oled.setTextSize(2);
                      oled.setCursor(60,20);
                      oled.println(rolledValueOne);
                    } else if (rolledValueOne ==1){
                      oled.setTextSize(1);
                      oled.setCursor(45,0); 
                      oled.println("Nat 1!");
                      oled.setTextSize(2);
                      oled.setCursor(60,20); 
                      oled.println(rolledValueOne);
                    } else if (rolledValueOne >=10&& rolledValueOne !=20){
                      oled.setTextSize(1);
                      oled.setCursor(30,0);
                      oled.println("Rolled Value");
                      oled.setTextSize(2);
                      oled.setCursor(54,20);
                      oled.println(rolledValueOne);
                    } else if (rolledValueOne ==20){
                      oled.setTextSize(1);
                      oled.setCursor(45,0); 
                      oled.println("Nat 20!");
                      oled.setTextSize(2);
                      oled.setCursor(54,20);
                      oled.println(rolledValueOne);
                    }             
            break;
            case 1:
              if (rolledValueOne<rolledValueTwo){
                identyRoll= rolledValueTwo;
              } else {
                identyRoll= rolledValueOne;
              }

              if (identyRoll <=9&& identyRoll !=1){
                      oled.setTextSize(1);
                      oled.setCursor(30,0);
                      oled.println("Rolled Value");
                    } else if (identyRoll ==1){
                      oled.setTextSize(1);
                      oled.setCursor(45,0); 
                      oled.println("Nat 1!");
                    } else if (identyRoll >=10&& identyRoll !=20){
                      oled.setTextSize(1);
                      oled.setCursor(30,0);
                      oled.println("Rolled Value");
                    } else if (identyRoll ==20){
                      oled.setTextSize(1);
                      oled.setCursor(45,0); 
                      oled.println("Nat 20!");
                    } 
              oled.setTextSize(2);

              if (rolledValueOne <=9){
                      oled.setCursor(30,20);
                      oled.println(rolledValueOne);
                    } else if (rolledValueOne >=10){
                      oled.setCursor(24,20);
                      oled.println(rolledValueOne);
                    } 
              if (rolledValueTwo <=9){
                      oled.setCursor(90,20);
                      oled.println(rolledValueTwo);
                    } else if (rolledValueTwo >=10){
                      oled.setCursor(84,20);
                      oled.println(rolledValueTwo);
                    } 
            break;
            case -1:
              if (rolledValueOne<rolledValueTwo){
                identyRoll= rolledValueOne;
              } else {
                identyRoll= rolledValueTwo;
              }
              if (identyRoll <=9&& identyRoll !=1){
                      oled.setTextSize(1);
                      oled.setCursor(30,0);
                      oled.println("Rolled Value");
                    } else if (identyRoll ==1){
                      oled.setTextSize(1);
                      oled.setCursor(45,0); 
                      oled.println("Nat 1!");
                    } else if (identyRoll >=10&& identyRoll !=20){
                      oled.setTextSize(1);
                      oled.setCursor(30,0);
                      oled.println("Rolled Value");
                    } else if (identyRoll ==20){
                      oled.setTextSize(1);
                      oled.setCursor(45,0); 
                      oled.println("Nat 20!");
                    } 
              oled.setTextSize(2);

              if (rolledValueOne <=9){
                      oled.setCursor(30,20);
                      oled.println(rolledValueOne);
                    } else if (rolledValueOne >=10){
                      oled.setCursor(24,20);
                      oled.println(rolledValueOne);
                    } 
              if (rolledValueTwo <=9){
                      oled.setCursor(90,20);
                      oled.println(rolledValueTwo);
                    } else if (rolledValueTwo >=10){
                      oled.setCursor(84,20);
                      oled.println(rolledValueTwo);
                    } 
                   
            break;
                    
            }
        delay(500);
        oled.setTextSize(1);
        oled.setCursor(30,48); 
        oled.println("Bonus: ");
        switch (bonusMod) {
          case 10 ... 99: 
          oled.setTextColor(WHITE);
          oled.setCursor(85, 48); 
          oled.println(bonusMod);
          oled.setCursor(79, 48); 
          oled.println("+");
          break;
          case -9 ... -1: 
          oled.setTextColor(WHITE);
          oled.setCursor(79, 48); 
          oled.println(bonusMod);
          break;
          case -99 ... -10: 
          oled.setTextColor(WHITE);
          oled.setCursor(79, 48); 
          oled.println(bonusMod);
          break;
          case 0 ... 9:
          oled.setTextColor(WHITE);
          oled.setCursor(85, 48); 
          oled.println(bonusMod);
          oled.setCursor(79, 48); 
          oled.println("+");
          break;
      }
      
      gameState++;
    break;
    case 6: //small delay
      delay(1000);
      gameState++;
    break;
    case 7: 
      //finalRoll =1;
      oled.setTextSize(1);
      oled.setCursor(35,0);
      oled.println("Final Roll");
      oled.setTextSize(3);
      if (finalRoll <=9){
        oled.setCursor(57,25);
        oled.println(finalRoll);
        } else {
        oled.setCursor(45,25);
        oled.println(finalRoll);
        }
        gameState++;
    break;
    case 8:
      bonusMod=0;
      rollMod =0;
      diceState = 5;
      delay(2000);
      gameState=0;
    break;


  }
   oled.display();
}



void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 3; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }
    // initialize OLED display with I2C address 0x3C
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("failed to start SSD1306 OLED"));
    while (1);
  }

  delay(2000);         // wait two seconds for initializing
  oled.clearDisplay(); // clear display

  oled.setTextSize(1);         // set text size
  oled.setTextColor(WHITE);    // set text color
  oled.setCursor(0, 2);       // set position to display (x,y)
  oled.println("Robotronix"); // set text
  oled.display();  
  randomSeed(analogRead(A0));
}

void loop() {
  //Serial.println(rand()% diceValues[diceState]+1);
  
updateControls();
oled.clearDisplay(); 
drawUI();

bobCounter++;  
  

}