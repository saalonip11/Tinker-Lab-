
int pot = A0;
int value;

void setup()
{
    Serial.begin(9600);
}

void loop()
{
    value = analogRead(pot);

    Serial.print("Potentiometer Value: ");
    Serial.println(value);

    delay(500);
}
