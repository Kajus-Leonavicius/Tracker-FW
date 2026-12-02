#include <stdio.h>
#include <driver/uart.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "parser.h"
#include <stdbool.h>


#define BAUD_RATE 115200
#define RX_BUFFER_SIZE 256
#define BUFFER_SIZE 128
#define COMMAND_BUFFER_SIZE 128

const uart_port_t UART_PORT = UART_NUM_0;

uint8_t buffer[BUFFER_SIZE];

uart_config_t uart_config = {
    .baud_rate = BAUD_RATE,
    .data_bits = UART_DATA_8_BITS,
    .parity = UART_PARITY_DISABLE,
    .stop_bits = UART_STOP_BITS_1,
    .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    .source_clk = UART_SCLK_DEFAULT,
};



int read_uart(){
    int length = uart_read_bytes(UART_PORT, buffer, sizeof(buffer), pdMS_TO_TICKS(100));
    return length;
}

void app_main(void)
{


    ESP_ERROR_CHECK(uart_driver_install(UART_PORT, RX_BUFFER_SIZE, 0,0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(UART_PORT, &uart_config));
    ESP_ERROR_CHECK(gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT));

    char command_buffer[COMMAND_BUFFER_SIZE];
    int index_counter =0;
    bool line_overflow = false;
    

    while(1){
        int read_data = read_uart();

        if(read_data < 0){
            printf("klaida \n");
        }else if(read_data == 0){
            continue;
        }else{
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
                    //nieko nedarom jeigu eilute yra perpildyta 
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