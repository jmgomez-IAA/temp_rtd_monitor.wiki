/*
  @author jmgomez
  @brief Sense the value of temperature using a PT1000.
  @description pt1000 device resistence varies with the temperature, 
  the ouput of the RTD is amplfied following the proposal [1]

  The output is approximated by a linear equation extracted from experiment.

  y= y1 + (y2-y1)/(x2-x1)*(x-x1)

  Temp   |  Res    | ADC
    0º   | 1000    | 188
    20   | 1078    | 281
    50   | 1194    | 421
    100  | 1365    |

    y = 0 + [50/(421-188)]x - [50/(421-188)]*188 = 0.21459x - 0.21459*188


  [1] [https://www.aeq-web.com/pt1000-temperature-sensor-arduino-lm358-messwandler/?lang=en]

*/

int sensorPin = A0;    // select the input pin for the potentiometer
int ledPin = 13;      // select the pin for the LED
int sensorValue = 0;  // variable to store the value coming from the sensor
int outputValue = 0;

float vt_factor = 1.88;
float offset = 0;
float CoefA = 0.078692461;
float CoefX = 0.17303295;

void setup() {
  // declare the ledPin as an OUTPUT:
  pinMode(ledPin, OUTPUT);

  // initialize serial communications at 9600 bps:
  Serial.begin(9600);
  
}

void loop() {
  // read the value from the sensor:
  sensorValue = analogRead(sensorPin);
  float voltajeValue = sensorValue*(5.0 / 1023.0);
  
  float temp_c = (((voltajeValue * 100) / vt_factor) + offset);
  float temp_inter = CoefX*sensorValue - CoefA;
  
// print the results to the Serial Monitor:
  Serial.print("Temp Interpolado Lineal= ");
  Serial.print(temp_inter);
  Serial.print("\tTemp Frikki = ");
  Serial.print(temp_c);
  Serial.print("\tADC sensor = ");
  Serial.println(sensorValue);
  
  // turn the ledPin on
  digitalWrite(ledPin, HIGH);
  // stop the program for <sensorValue> milliseconds:
  delay(sensorValue);
  // turn the ledPin off:
  digitalWrite(ledPin, LOW);
  // stop the program for for <sensorValue> milliseconds:
  delay(sensorValue);

  
  delay(5);
}
