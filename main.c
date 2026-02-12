#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "driver/gpio.h"      
#include "esp_random.h"

#define UART_NUM UART_NUM_0
#define BUF_SIZE 1024
#define LED_GPIO GPIO_NUM_2   

void jogo_task(void *pvParameter) {
    uint8_t data[BUF_SIZE];
    int numero_secreto = esp_random() % 101; 

    printf("\n🎮 Mini-jogo iniciado!\n");
    printf("Adivinhe o número entre 0 e 100:\n");

    while (1) {
        int len = uart_read_bytes(UART_NUM, data, BUF_SIZE - 1, pdMS_TO_TICKS(100));

        if (len > 0) {
            data[len] = '\0';
            strtok((char *)data, "\r\n");
            
            int chute = atoi((char *)data);

            if (chute == numero_secreto) {
                printf("🎉 ACERTOU! O número era %d.\n", numero_secreto);

                // LIGA LED
               for (int i=0; i<10; i++) { 
               gpio_set_level(2,1);
               vTaskDelay(150 / portTICK_PERIOD_MS);
               gpio_set_level(2,0);
               vTaskDelay(150 / portTICK_PERIOD_MS);
              }

                numero_secreto = esp_random() % 101;
                printf("\n--- Novo jogo! Tente adivinhar o novo número (0-100) ---\n");
            } 
            else if (chute < numero_secreto) {
                printf("⬆️ MAIOR! (Você digitou %d)\n", chute);
            } 
            else {
                printf("⬇️ MENOR! (Você digitou %d)\n", chute);
            }
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void app_main(void) {

    // CONFIGURA LED COMO SAÍDA
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << LED_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);

    // Configuração UART
    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE
    };

    uart_param_config(UART_NUM, &uart_config);
    uart_driver_install(UART_NUM, BUF_SIZE * 2, 0, 0, NULL, 0);

    xTaskCreate(jogo_task, "jogo_task", 4096, NULL, 1, NULL);
}
