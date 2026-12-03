// MechatWingHX711.ino
// Mearuring 4 tensometers by HX711 module
// Scale 200 is OK


#include <HX711.h>
#include <LiquidCrystal_I2C.h>


HX711 scale1;
HX711 scale2;
HX711 scale3;
HX711 scale4;


long data1, data2, data3, data4; //data sensed from 4 tensometers
String str1, str2, str3, str4; //string to display on LCD


const int LOADCELL1_DOUT_PIN = 2; // DOUT pin for load cell 1
const int LOADCELL2_DOUT_PIN = 3;  
const int LOADCELL3_DOUT_PIN = 4;
const int LOADCELL4_DOUT_PIN = 5;

const int LOADCELL1_SCK_PIN = 6; // SCK pin for load cell 1
const int LOADCELL2_SCK_PIN = 6;
const int LOADCELL3_SCK_PIN = 6;
const int LOADCELL4_SCK_PIN = 6;  

//Tensometer constants
const float KY1=-0.020891457;
const float KY2=-0.022977337;
const float KZ1=0.022378818;
const float KZ2=0.024382629;
const float delta=0.04;
const float a1=0.015; //distance of the first tensometer from the base
const float a2=0.055; //distance of the second tensometer from the base

float FY, FZ; //forces in Y and Z directions
float xY, xZ; //positions of the forces in Y and Z directions



//LCD object
LiquidCrystal_I2C lcd(0x27,20,4);  // set the LCD address to 0x27 for a 16 chars and 2 line display




/* 
Total Clock Pulses	Next Selected Channel	Programmable Gain
25 pulses	Channel A	128
26 pulses	Channel B	32

Hardware Wiring
Both channels share the same excitation voltage (E+ and E-):
• Load Cell 1: Connect Excitation to E+ / E- and Signal to A+ / A-.
• Load Cell 2: Connect Excitation to the same E+ / E- pins and Signal to B+ / B- 
*/


void setup(){

  Serial.begin(115200); // Start serial communication at 9600 baud rate

  scale1.begin(LOADCELL1_DOUT_PIN, LOADCELL1_SCK_PIN); // Initialize the HX711 module for load cell 1
  scale2.begin(LOADCELL2_DOUT_PIN, LOADCELL2_SCK_PIN);
  scale3.begin(LOADCELL3_DOUT_PIN, LOADCELL3_SCK_PIN);
  scale4.begin(LOADCELL4_DOUT_PIN, LOADCELL4_SCK_PIN);

  scale1.set_gain(128); // Set the gain for load cell 1 (128 for channel A) 
  scale2.set_gain(128);
  scale3.set_gain(128);
  scale4.set_gain(128);

  
  // Set your calibration factors here
  scale1.set_scale(200); // Set the calibration factor for load cell 1
  scale2.set_scale(200);
  scale3.set_scale(200);
  scale4.set_scale(200);
  

  scale1.tare(); // Reset the scale to 0
  scale2.tare();
  scale3.tare();
  scale4.tare();

    //LCD settings
  lcd.init();
  // Print a message to the LCD.
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("MechaTwing FORCE");
}


void loop(){
  //sensing from HX711 module, channel A, gain 128
  // 1. Read Channel A (Gain 128)


  //data1 = scale1.read();
  data1 = scale1.get_units(5);
  data2 = scale2.get_units(5);
  data3 = scale3.get_units(5);
  data4 = scale4.get_units(5);

  str1=num2str(data1);
  str2=num2str(data2);
  str3=num2str(data3);
  str4=num2str(data4);

  Serial.print("Data 1: ");
  Serial.print(data1);
  Serial.print(" Data 2: ");
  Serial.print(data2);
  Serial.print(" Data 3: ");
  Serial.print(data3);
  Serial.print(" Data 4: ");
  Serial.print(data4);


  lcd.setCursor(0,1);
  lcd.print(make_str(str1, 10));
  
  lcd.setCursor(10,1);
  lcd.print(make_str(str2, 10));
  

  lcd.setCursor(0,2);
  lcd.print(make_str(str3, 10));

  lcd.setCursor(10,2);
  lcd.print(make_str(str4, 10));

  //delay(100); // Delay for 0.1 second before the next reading

  //sensor calibration
  // sensors: yI, yII, zI, zII
  // force Y  distance  
  //real force
  //F=(k1*MM1 - k2*MM2)/delta; 
  //MM are measured values from sensors, k1, k2 are calibration constants, delta is distance between sensors
  FY=(KY1*data1 - KY2*data2)/delta;
  FZ=(KZ1*data3 - KZ2*data4)/delta;
  xY=KY1*data1/FY + a1;
  xZ=KZ1*data3/FZ + a1;

  lcd.setCursor(0,3);
  lcd.print("FY:");
  lcd.setCursor(3,3);
  lcd.print(make_str(num2str(FY), 7));
  lcd.setCursor(9,3);
  lcd.print("FZ:");  
  lcd.setCursor(13,3);
  lcd.print(make_str(num2str(FZ), 7));
  Serial.print("  FY: ");
  Serial.print(FY);   
  Serial.print(" FZ: ");
  Serial.print(FZ);
  Serial.print("  lY: ");
  Serial.print(xY);  
  Serial.print(" lZ: ");
  Serial.println(xZ);

  //delay(200); // Delay for 0.2 second before the next reading
}

/*  ADDITIONAL FUNCTIONS */
String make_str(String str, int len){
    for(int i = 0; i < (len - str.length()); i++)
        str += ' ';  
    return str;
}

String num2str(int number){
    return String(number);
}

