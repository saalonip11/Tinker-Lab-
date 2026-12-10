
int sensor = A0;
float voltage;
float temperature;

void setup()
{
    Serial.begin(9600);
}

void loop()
{
    int value = analogRead(sensor);

    voltage = value * (5.0 / 1023.0);

    temperature = (voltage - 0.5) * 100;

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    delay(1000);
}
