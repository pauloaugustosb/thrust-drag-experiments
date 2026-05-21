float t_on_us = 1650.0; 
float t_off_us = 1000000.0/490.0 - t_on_us;
uint64_t start_time = 0, current_time = 0;

void setup() {
  Serial.begin(9600);
  pinMode(7, OUTPUT);
  digitalWrite(7, LOW);
  Serial.println(t_off_us);
  Serial.println(t_on_us);
  delay(30000);
  start_time = millis();
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.length() > 0) {
      float new_t_on = input.toFloat();
      if (new_t_on > 0) {
        t_on_us = new_t_on;
        t_off_us = 1000000.0/490.0 - t_on_us;
        Serial.print("Novo t_on_us: ");
        Serial.println(t_on_us);
      } else {
        Serial.println("Valor invalido. Insira um numero positivo.");
      }
    }
    while (Serial.available() > 0) Serial.read();
  }

  current_time = millis();
  if((current_time - start_time) > 6000){
    digitalWrite(7, HIGH);
    delayMicroseconds(t_on_us);
    digitalWrite(7, LOW);
    delayMicroseconds(t_off_us);
  }
  else if(((current_time - start_time) > 4000) && ((current_time - start_time) < 6000)){
    digitalWrite(7, LOW);
  }
  else if(((current_time - start_time) > 2000) && ((current_time - start_time) < 4000)){
    digitalWrite(7, HIGH);
    delayMicroseconds(1000);
    digitalWrite(7, LOW);
    delayMicroseconds(1000000.0/490.0 - 1000);
  }
  else{
    digitalWrite(7, HIGH);
    delayMicroseconds(2000);
    digitalWrite(7, LOW);
    delayMicroseconds(1000000.0/490.0 - 2000);
  }
}
