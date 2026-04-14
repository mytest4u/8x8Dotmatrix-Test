//    Stefan 2.4.26 Test Matrix 8x8
//    FILE: MATRIX7219_demo.ino
//  AUTHOR: Rob Tillaart
// PURPOSE: demo of MATRIX7219 8x8 LED MATRIX MAX7219
//     URL: https://github.com/RobTillaart/MATRIX7219


#include "MATRIX7219.h"  // HW Unterstützung 8x8 Dot

uint8_t dataPin   = 2;
uint8_t selectPin = 3;
uint8_t clockPin  = 4;

uint8_t count     = 2;  // Anzahl der Displays

MATRIX7219 mx(dataPin, selectPin, clockPin, count);

 int zahlen[10][8] = {
 {0,126,129,129,129,126,0,0},    //0
 {0,0,0,4,130,255,128,0},        //1
 {0,194,161,145,137,134,0,0},    //2
 {0,66,129,137,137,118,0,0},     //3
 {0,15,8,254,8,8,0,0},           //4
 {0,143,137,137,113,0,0},        //5
 {0,126,137,137,137,113,0,0},    //6
 {0,0,193,49,13,3,0,0},          //7
 {0,118,137,137,137,118,0,0},    //8
 {0,70,137,137,137,126,0,0}      //9
 };

  int de[8] = {0,255,137,137,137,129,0,0}; // Zeichen E
  int dz1[8] = {0,0,0,4,130,255,128,0}; // Zeichen 1

  int dline[8] = {1,2,4,8,16,32,64,128};  // Zeicehn Schräge Linie

 int dnr = -1;

void setup()
{ 
  int disp;
  int zahl=1;


// ---- Ausgabe S-Monitor -----
  Serial.begin(9600);
  Serial.println();
  Serial.println(__FILE__);
  Serial.print("MATRIX7219_LIB_VERSION: ");
  Serial.println(MATRIX7219_LIB_VERSION);
  Serial.println();


// ---- Display initieren -----
  disp = mx.getMatrixCount();
  Serial.println(disp);  // Ausgabe Anzahl Displays in Reihe

  mx.begin();
  mx.clear();
  mx.setBrightness(1);  // Helligkeit 0-15

  //  ----------- Test Display 1-4 --------
  delay(10);
  mx.setRow(1, 1, 1);
  delay(10);
  mx.setRow(3, 2, 2);
  delay(10);
  mx.setRow(4, 4, 3);
  delay(10);
  mx.setRow(5, 8, 4);
  delay(100);

// ---- helligkeits Test --------
    for (int n = 0; n < 5; n++)
    {
      mx.setBrightness(n);
      delay(20);
    }


// --------- Start ---------
      mx.setBrightness(1);

  //  Serial.println(mx.getMatrixCount());
  //
  //  for (int n = 1; n < 9; n++)
  //  {
  //    mx.setRow(n, random(255), 1);
  //  }
  //  for (int n = 1; n < 7; n++)
  //  {
  //    mx.setBrightness(n, 0);
  //    delay(100);
  //  }
  //  mx.setBrightness(3, 0);
  //  delay(100);
}


void loop()
{
  int n = 1;
  if (dnr<9) {
     dnr++; 
    }
    else
    {
     dnr = 0;
    }

  for (int nv = 0; nv < 9; nv++) // Zeilen Shifter Offset
  {

     for ( n = 1; n < 9; n++)   //  Zeichen aus lesen
     {
     //int be = zahlen[2][n-1];
     //int z1 = zahlen[3][n-1];
     //int be = de[n-1];
     //int z1 =  dz1[n-1];
   // Serial.print(n);  
   // Serial.print("  ");
   // Serial.println(zahl);

      //mx.setReverse(false);
      mx.setInvert(false);

       if (n+nv<9){              // prüfe ob immerhalb Matrix
       mx.setRow(n+nv, zahlen[dnr][n-1], 1); // Dann Ausgabe
       mx.setRow(n+nv, zahlen[dnr][n-1], 2); // Dann Ausgabe
      //delay(10);
       // mx.setInvert(true);
       // mx.setReverse(true);
       // mx.setRow(n+nv, be, 2);  
       }
           else {
         //dnr = 2;
      //mx.setRow(n, be, 2); // Dann Ausgabe auf dnr Display
       }
      //mx.setRow(n+nv, be, dnr); // Dann Ausgabe auf dnr Display

         }
     delay(100);
     // mx.clear();
     // delay(100);

  
  }


}
  


//  -- END OF FILE --