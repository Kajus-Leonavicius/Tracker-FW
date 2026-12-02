#include <stdio.h>
#include <string.h>
#include "parser.h"
#include <stdbool.h>
#include "driver/gpio.h"

static bool led_state = false;



void handle_command(const char line[]){

   if(strcmp(line, "AT") == 0){
        printf("OK\r\n");
   }else if (strcmp(line, "AT+LED=1")== 0)
   {
        gpio_set_level(LED_PIN, 1);
        led_state = true;
        printf("OK\r\n");
   }else if (strcmp(line, "AT+LED=0")== 0)
   {
        gpio_set_level(LED_PIN, 0);
        led_state = false;
        printf("OK\r\n");
   }else if (strcmp(line, "AT+LED?")== 0)
   {
        if(led_state == true){
          printf("+LED: 1\r\n");
          printf("OK\r\n");
        }else if(led_state == false){
          printf("+LED: 0\r\n");
          printf("OK\r\n");
        }
   }
   else{
        printf("ERROR\r\n");
   }
   
}