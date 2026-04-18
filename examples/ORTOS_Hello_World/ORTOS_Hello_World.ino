/*
  Comments have been removed from this version to make the program easier to read. 
  If you need explanations of the code, open the ORTOS_tutorial example.
*/

#include <ObjectiveRTOS.h>

void setup()
{
  configure_timer();
  Serial.begin(115200);
  pinMode(13, OUTPUT);
}

void loop()
{
  //nothing to do
}



// ======================================================
// CONFIGURATION
// ======================================================

// An interrupt will be set every 1ms to run the scheduler process.


#define SCHEDULER_TICKS_PER_SECOND 1000

void configure_timer()
{
  cli();
  TCCR2A = (1 << WGM21);
  TCCR2B = (1 << CS22);
  OCR2A = 249;
  TIMSK2 = (1 << OCIE2A);
  sei();
}

ISR(TIMER2_COMPA_vect)
{
  ORTOS_next_tick(); 
}




// ======================================================
// EXAMPLES OF TASK
// ======================================================


// TASK 1
class cyclic_task_example : public runnable
{
public:
  int time;

  cyclic_task_example()
  {
    time = 0;
    start_task();
  }
  
  void run()
  {
    Serial.print(F("TASK 1: Current time: "));
    Serial.println(time++);
    rerun_task(SECONDS(1));
  }
};
cyclic_task_example task1;



// TASK 2
void sequential_task_example()
{
  Serial.print(F("TASK 2: "));
  delay_task(MILLISECONDS(100));
  Serial.print(F("Hello"));
  delay_task(MILLISECONDS(100));
  Serial.print(F(" World"));
  delay_task(MILLISECONDS(100));
  Serial.print(F("!!"));
  delay_task(MILLISECONDS(100));
  Serial.print(F("!\n"));
  delay_task(MILLISECONDS(500));
  delay_task(SECONDS(2));
  
  Serial.println(F("TASK 2: Generating a task using lambda..."));
  delay_task(MILLISECONDS(100));

  // TASK 3
  new task([](){
      Serial.println(F("TASK 3: The task was generated successfully"));
      digitalWrite(13, HIGH);
      delay_task(MILLISECONDS(500));

      for(int i = 0; i < 10; i++)
      {
        Serial.print(F("TASK 3: "));
        Serial.print(i);
        Serial.println(F("/10"));
        delay_task(MILLISECONDS(20));
      }
  
      digitalWrite(13, LOW);
      Serial.println(F("TASK 3: The task has been completed successfully"));
      delete current_task;
  }); // End of task 3.

  rerun_task(SECONDS(2));
}
task task2(sequential_task_example, MILLISECONDS(200));

