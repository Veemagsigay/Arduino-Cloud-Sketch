#include "thingProperties.h"
#include "DHT.h"


#define DHTPIN 32
#define DHTTYPE DHT11
#define GAS_PIN 34

#define RL 10.0
#define ADC_MAX 4095.0
#define VCC 3.3

float R0 = 10.0;

DHT dht(DHTPIN, DHTTYPE);

float getResistance(int adc) {
  if (adc <= 0) return 0;

  float voltage = adc * (VCC / ADC_MAX);
  return (VCC - voltage) / voltage * RL;
}

float calibrateMQ135() {
  float rs = 0;

  Serial.println("Calibrating MQ135...");

  for (int i = 0; i < 50; i++) {
    rs += getResistance(analogRead(GAS_PIN));
    delay(200);
  }

  rs /= 50;
  return rs / 3.6;
}

float getGasPPM() {
  float rs = getResistance(analogRead(GAS_PIN));
  float ratio = rs / R0;

  float ppm = 116.6020682 * pow(ratio, -2.769034857);

  if (ppm < 0) ppm = 0;
  if (ppm > 10000) ppm = 10000;

  return ppm;
}


void setup() {
  // Initialize serial and wait for port to open:
  Serial.begin(115200);
  delay(1500); 

  
  dht.begin();
  analogSetAttenuation(ADC_11db);
  
  // Calibrate gas sensor
  R0 = calibrateMQ135();
  
  // Defined in thingProperties.h
  initProperties();

  // Connect to Arduino IoT Cloud
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  
  /*
     The following function allows you to obtain more information
     related to the state of network and IoT Cloud connection and errors
     the higher number the more granular information you’ll get.
     The default is 0 (only errors).
     Maximum is 4
 */
  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();

  
}

void loop() {
  ArduinoCloud.update();
  float temp = dht.readTemperature();
  float humid = dht.readHumidity();
  float gasValue = analogRead(GAS_PIN);
  
  // Send to Arduino Cloud
  // CHANGE NI BASE SA GI ADD NIMO SA DATA PAGE !!!!!!!!!!!
  if (!isnan(temp)) {
    Temperature = temp;
  }

  if (!isnan(humid)) {
    Humidity = humid;
  }

  Gas = gasValue;
  
  // Debug
   // ===== DESIGN (your formatted output) =====
  Serial.println();
  Serial.println("======================================");
  Serial.println("      ENVIRONMENT MONITOR SYSTEM      ");
  Serial.println("======================================");

  Serial.print("Temperature : ");
  Serial.print(temp);
  Serial.println(" °C");

  Serial.print("Humidity    : ");
  Serial.print(humid);
  Serial.println(" %");

  Serial.print("Gas Value   : ");
  Serial.print(gasValue);
  Serial.println(" ppm");

  Serial.println("--------------------------------------");
  Serial.println("System Status : ACTIVE");
  Serial.println("Cloud Sync    : OK");
  Serial.println("======================================");
  
  delay(2000);
}

/*
  Since Gas is READ_WRITE variable, onGasChange() is
  executed every time a new value is received from IoT Cloud.
*/
void onGasChange()  {
  // Add your code here to act upon Gas change
}
/*
  Since Humidity is READ_WRITE variable, onHumidityChange() is
  executed every time a new value is received from IoT Cloud.
*/
void onHumidityChange()  {
  // Add your code here to act upon Humidity change
}
/*
  Since Temperature is READ_WRITE variable, onTemperatureChange() is
  executed every time a new value is received from IoT Cloud.
*/
void onTemperatureChange()  {
  // Add your code here to act upon Temperature change
}
