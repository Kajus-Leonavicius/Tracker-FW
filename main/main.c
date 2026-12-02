#include <stdio.h>
#include <driver/uart.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "parser.h"


#define BAUD_RATE 115200
#define len 64

const uart_port_t UART_PORT = UART_NUM_0;

uint8_t buffer[128];

uart_config_t uart_config = {
    .baud_rate = BAUD_RATE,
    .data_bits = UART_DATA_8_BITS,
    .parity = UART_PARITY_DISABLE,
    .stop_bits = UART_STOP_BITS_1,
    .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    .source_clk = UART_SCLK_DEFAULT,
};



int read_uart(){
    int length = uart_read_bytes(UART_PORT, buffer, len, 100);
    return length;
}

void app_main(void)
{
    uart_driver_install(UART_PORT, 256, 0,0, NULL, 0);
    uart_param_config(UART_PORT, &uart_config);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

    char command_buffer[128];
    int index_counter =0;
    

    while(1){
        int read_data = read_uart();
        bool line_overflow = false;

        if(read_data < 0){
            printf("klaida \n");
        }else if(read_data == 0){
            continue;
        }else{
            buffer[read_data] = '\0';

            //eilutes surinkimas
            for (int i = 0; i < read_data; i++) {

                if(buffer[i] == '\n' || buffer[i] == '\r') {
                    if(line_overflow) {
                        printf("ERROR\r\n");
                        line_overflow = false; 
                    }else if (index_counter != 0) {
                        command_buffer[index_counter] = '\0';
                        handle_command(command_buffer);
                    }
                    index_counter = 0;

                }else if (line_overflow){

                }else if (index_counter < sizeof(command_buffer) - 1) {
                    command_buffer[index_counter] = buffer[i];
                    index_counter++;

                }else {
                    line_overflow = true;
                }
            }
        }
    }
}