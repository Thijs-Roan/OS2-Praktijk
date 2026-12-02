// press2.ino 
// MIT License (see file LICENSE)
// uitgebreid met Semaphore en interrupt

#include "time.h"

// LED is active high
#define GPIO_LED_SEM  14 
#define BUTTON1_PIN  27     
#define BUTTON2_PIN  26     

#define BUTTON_TIMER_INTERVAL_MS             15
#define DEBOUNCE_TIME  30 // the debounce time in millisecond, increase this time if it still chatters

volatile unsigned long  lastDebounceTime_button1  = ... ;
volatile unsigned long  lastDebounceTime_button2  = ... ;
volatile bool           SwitchReset_button1       = ... ;
volatile bool           SwitchReset_button2       = ... ;

volatile bool           buttonPressed_button1     = ... ;
volatile bool           alreadyTriggered_button1  = ... ;
volatile bool           buttonPressed_button2     = ... ;
volatile bool           alreadyTriggered_button2  = ... ;

static TaskHandle_t Taskhandle_task_blink_led;

//Declare SemaphoreHandle
volatile static SemaphoreHandle_t sem_led;
volatile unsigned int sem_counter = 0;                       // telt aantal keren dat semaphore is aangevraagd

#define BUTTON1_RATE 400                                      // toggle frequentie voor LED als button1 is ingedrukt
#define BUTTON2_RATE 200                                      // toggle frequentie voor LED als button2 is ingedrukt
volatile unsigned int flag_blink_rate ;                       // flag: toggle frequentie voor LED 
volatile bool flag_start_blink_sem_led  = false;              // flag: geeft aan of het togglen moet beginnen. van ButtonCheck() aan loop()

hw_timer_t *Button_timer = NULL;


/* zie voor uitleg over IRAM_ATTR bijvoorbeeld https://esp32.com/viewtopic.php?t=4978 */
void IRAM_ATTR ISR_Falling_button1();     // in code van opgave 5 (week3): Falling_button1() 
void IRAM_ATTR ISR_Rising_button1();      // in code van opgave 5 (week3): Rising_button1() 
void IRAM_ATTR ISR_Falling_button2();     // in code van opgave 5 (week3): Falling_button1() 
void IRAM_ATTR ISR_Rising_button2();      // in code van opgave 5 (week3): Rising_button2() 
void IRAM_ATTR ISR_on_Button_timer();     // in code van opgave 5 (week3): HWCheckButton();
void IRAM_ATTR ButtonCheck();


// Rising ISR for button1
void IRAM_ATTR ISR_Rising_button1() {
  // ... voeg code toe
}

// Falling ISR for button1
void IRAM_ATTR ISR_Rising_button1() {
  // ... voeg code toe
}

// Rising ISR for button2
void IRAM_ATTR ISR_Rising_button2() {
  // ... voeg code toe
}

// Falling ISR for button2
void IRAM_ATTR ISR_Rising_button2() {
  // ... voeg code toe
}

void IRAM_ATTR ISR_on_Button_timer(void) // in code van opgave 5: HWCheckButton();
{
  // ... voeg code toe
}

/* in onderstaande functie het aanroepen van ToggleLED vervangen door flag variabelen flag_blink_rate en flag_start_blink_sem_led 
te zetten waarmee wordt aangegeven dat LED moet gaan knipperen en met welke frequentie
*/
void IRAM_ATTR ButtonCheck()
{
  boolean SwitchState_button1 = (digitalRead(BUTTON1_PIN));
  boolean SwitchState_button2 = (digitalRead(BUTTON2_PIN));

  // check button 1
  if (!SwitchState_button1 && SwitchReset_button1)
  {
    // ToggleLED();
    flag_blink_rate = ...;              // voeg code toe
    flag_start_blink_sem_led  = ...;    // voeg code toe
    SwitchReset_button1 = false;
  }
  else if (SwitchState_button1)
    SwitchReset_button1 = true;
  
  // check button 2
  // ...  voeg code toe voor button 2
}


// 
// blink_sem_led task:
//
static void blink_sem_led_task(void *argp) {

  int rate = (int) argp;  
  sem_counter++;
  int sem_counter_task = sem_counter; // use local var to store sem_counter during execution of this task, because 
                                      // sem_counter may change if another button is pushed before finishing this task
  
  //set Semaphore and when done relase the Semaphore
  printf("\tblink_sem_led_task: Semaphore is requested. \t\tCounter = %d \tRate = %d\r\n", sem_counter_task, rate );
  if (xSemaphoreTake(sem_led, portMAX_DELAY) == pdPASS){
    printf("\tblink_sem_led_task: Semaphore is taken. \t\tCounter = %d \tRate = %d\r\n", sem_counter_task, rate );

    // toggele LED with required frequency (rate)
    int count = 0;
    while (count<10){
      digitalWrite(GPIO_LED_SEM,HIGH);
      delay(rate);
      digitalWrite(GPIO_LED_SEM,LOW);
      delay(rate);
      count++;
    }
  }

  //free Semaphore
  printf("\tblink_sem_led_task: Semaphore is given (released). \tCounter = %d \tRate = %d\r\n", sem_counter_task, rate ); 
  xSemaphoreGive(sem_led);

  // voeg code toe om deze taak te verwijderen
  ...;
}


//
// Initialization:
//
void setup() {
  
  delay(2000);          // Allow USB to connect
  
  // create here binary Semaphore and release the Semaphore
  sem_led = xSemaphoreCreateBinary();
  xSemaphoreGive(sem_led);

  pinMode(GPIO_LED_SEM,OUTPUT);
  pinMode(BUTTON1_PIN,INPUT_PULLUP);
  pinMode(BUTTON2_PIN,INPUT_PULLUP);

  
  // interrupts for button1
  // voeg code toe om de juiste ISR te activeren bij een interrupt
  attachInterrupt(digitalPinToInterrupt(BUTTON1_PIN), ... , FALLING); 
  attachInterrupt(digitalPinToInterrupt(BUTTON1_PIN), ... , RISING);

  // interrupts for button2
  // voeg code toe om de juiste ISR te activeren bij een interrupt  
  attachInterrupt(digitalPinToInterrupt(BUTTON2_PIN), ... , FALLING);
  attachInterrupt(digitalPinToInterrupt(BUTTON2_PIN), ... , RISING);

  delay(1000);  // needed because otherwise no info is printed to serial monitor in setup
  Serial.begin(115200);
  while (!Serial);

  //printf("\nStarting ISR_Timer_Switch on ");
  Serial.print(F("\nStarting ISR_Timer_Switch on ")); Serial.println(ARDUINO_BOARD);
  //Serial.println(ESP32_TIMER_INTERRUPT_VERSION); 
  Serial.print(F("CPU Frequency = ")); Serial.print(F_CPU / 1000000); Serial.println(F(" MHz"));
  Serial.println();     

  /*  
    The speed of a timer which is running at a clock frequency of CPU Frequency=240MHz, 
        will be 240MHz or 24000000MHz for a prescaler value of 1 and 
        will be 1MHz or 1000000Hz for a prescaler value of 240.

    At the core of this module is the ESP32-D0WDQ6 chip*. The chip embedded is designed to be scalable and adaptive. 
    There are two CPU cores that can be individually controlled, and the clock frequency is adjustable from 80 MHz to 240 MHz.   
  */

  // definieer timer voor checken van knoppen (buttons)
  // Interval in microsecs (us),  ms ==> multiply by 1000
  // Be sure to place this HW Timer well ahead blocking calls, because it needs to be initialized.
  int prescaler = 80;  
  Button_timer = timerBegin(1, prescaler, true);
  // voeg code toe om de juiste ISR te activeren bij een interrupt  
  timerAttachInterrupt(Button_timer, &..., true); 
  timerAlarmWrite(Button_timer, BUTTON_TIMER_INTERVAL_MS * 1000, true);  // timer value in micro sec 
  timerAlarmEnable(Button_timer); // Start the timer
 
}


void loop() {
  // check if led needs to blink by inspecting the corresponding flag variable
  // voeg code toe om juist flag te inspecteren
  if ( ... ) {
    int app_cpu = xPortGetCoreID();
    int rate = flag_blink_rate; 
    BaseType_t rc;

    /* taak om LED te laten knipperen */
    // voeg code toe om taak te starten die de LED laat knipperen
    rc = xTaskCreatePinnedToCore(
          ... ,                 // voeg code toe om juiste taak uit te voeren
          "...",                // voeg code toe om juiste taak uit te voeren
          2048,     // Stack size
          (void * ) rate,    // frequentie:          
          2,        // Priority
          &Taskhandle_task_blink_led,       // Task handle
          app_cpu   // CPU
      );
    assert(rc == pdPASS);
    assert(Taskhandle_task_blink_led);

    // voeg code toe om, dmv flag variabele, aan te geven dat LED moet stoppen met knipperen 
    ... = false;
  }  

}
