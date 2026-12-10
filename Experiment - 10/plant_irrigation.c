
int sensor = A0;
int relay = 7;
int value;

void setup()
{
    pinMode(relay, OUTPUT);
    Serial.begin(9600);

    digitalWrite(relay, HIGH);
}

void loop()
{
    value = analogRead(sensor);

    Serial.print("Soil Moisture: ");
    Serial.println(value);

    if (value > 500)
    {
        digitalWrite(relay, LOW);
        Serial.println("Watering ON");
    }
    else
    {
        digitalWrite(relay, HIGH);
        Serial.println("Watering OFF");
    }

    delay(1000);
}
