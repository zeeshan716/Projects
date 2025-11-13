#include <Arduino.h>

int count1 = 0;
int count2 = 0;

const int ledPin1 = 2;
const int ledPin2 = 4;

void task1 (void *parameters);
void task2 (void *parameters);
void taskLed1 (void *parameters);
void taskLed2 (void *parameters);


void setup() {
  Serial.begin (9600);
  
  xTaskCreate(
    //parameteres: 6
    task1,       // fucntion name
    "Task 1",    // task name
    1000,        // stack size (memory allocation)
    NULL,        // task parameters
    1,           // task priority
    NULL         // task handler
  );

  xTaskCreate(
    //parameteres: 6
    task2,       // fucntion name
    "Task 2",    // task name
    1000,        // stack size (memory allocation)
    NULL,        // task parameters
    1,           // task priority
    NULL         // task handler
  );

  xTaskCreate(
    taskLed1,
    "Task LED 1",
    1000,
    NULL,
    1,
    NULL   
  );

  xTaskCreate(
    taskLed2,
    "Task LED 2",
    1000,
    NULL,
    1,
    NULL   
  );
}

void loop() {
  // put your main code here, to run repeatedly:
}

// put function definitions here:
void task1 (void *parameters){
  for (;;){
    // Serial.print ("Task 1 counter: ");
    Serial.print (count1++);
    // Serial.print (" | Running on Core: ");
    // Serial.println (xPortGetCoreID()); // this will print the core being used to perform this task
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}
void task2 (void *parameters){
  for (;;){
    // Serial.print ("Task 2 counter: ");
    Serial.print (count2++);
    // Serial.print (" | Running on Core: ");
    // Serial.println (xPortGetCoreID()); // this will print the core being used to perform this task
    vTaskDelay(100 / portTICK_PERIOD_MS); // this delay is used so that the serial monitor doesn't get flooded
  }
}
void taskLed1 (void *parameters){
    pinMode (ledPin1, OUTPUT);

    for (;;){
      digitalWrite (ledPin1, HIGH);
      vTaskDelay (1000 / portTICK_PERIOD_MS);
      digitalWrite (ledPin1, LOW);
      vTaskDelay (1000 / portTICK_PERIOD_MS);

      // Serial.print ("Led 1 is running on Core: ");
      // Serial.println (xPortGetCoreID());
    }
  }
void taskLed2 (void *parameters){
    pinMode (ledPin2, OUTPUT);

    for (;;){
      digitalWrite (ledPin2, HIGH);
      vTaskDelay (1000 / portTICK_PERIOD_MS);
      digitalWrite (ledPin2, LOW);
      vTaskDelay (1000 / portTICK_PERIOD_MS);

      // Serial.print ("led 2 is running on Core: ");
      // Serial.println (xPortGetCoreID());
    }
  }
