#include <stdio.h>
#include <string.h>
#include "parser.h"
#include "driver/gpio.h"




void handle_command(const char line[]){

   if(strcmp(line, "AT") == 0){
    printf("OK\r\n");
   }else if (strcmp(line, "AT+LED=1")== 0)
   {
    printf("paleista komanda: AT+LED=1");
    gpio_set_level(LED_PIN, 1);
   }else{
    printf("Error\r\n");
   }
   
}