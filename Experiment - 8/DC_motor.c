
int enable = 5;
int in1 = 7;
int in2 = 8;

void setup()
{
    pinMode(enable, OUTPUT);
    pinMode(in1, OUTPUT);
    pinMode(in2, OUTPUT);
}

void loop()
{
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);

    analogWrite(enable, 150);

    delay(3000);

    analogWrite(enable, 0);

    delay(1000);
}
