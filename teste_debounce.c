#include <stdio.h>
#include <stdlib.h>
#include "pico/stdlib.h"
#include "hardware/irq.h"
#include "hardware/gpio.h"


#define DEBOUNCE_TIME_US 50000  // Tempo de debounce de 50 ms para os botões

/* Definições dos pinos GPIO */
#define BUTTON_PIN_A 5 // Pino GPIO 5 para o botão A
#define BUTTON_PIN_B 6 // Pino GPIO 6 para o botão B

/* Variáveis globais */
int state = 0; // Estado atual do sistema
volatile int button_press_count_a = 0; // Contador de pressões do botão A
volatile int button_press_count_b = 0; // Contador de pressões do botão B

/* Variáveis para debounce dos botões */
absolute_time_t last_press_time_a;
absolute_time_t last_press_time_b;

/* Cabeçalho das funções utilizadas */
void gpio_irq_handler(uint gpio, uint32_t events); // Função de tratamento de interrupção dos botões
bool repeating_timer_callback(struct repeating_timer *t); // Função de callback para o temporizador repetitivo a cada 1 segundo,

/* Função de tratamento de interrupção dos botões */
void gpio_irq_handler(uint gpio, uint32_t events){
    absolute_time_t now = get_absolute_time();

    // Verifica se o botão A foi pressionado
    if (gpio == BUTTON_PIN_A) {
        if (absolute_time_diff_us(last_press_time_a, now) > DEBOUNCE_TIME_US) {
            last_press_time_a = now;  // Atualiza o tempo da última ativação
            button_press_count_a++;   // Incrementa o contador de pressões
        }
    }

    // Verifica se o botão B foi pressionado
    if (gpio == BUTTON_PIN_B) {
        if (absolute_time_diff_us(last_press_time_b, now) > DEBOUNCE_TIME_US) {
            last_press_time_b = now;  // Atualiza o tempo da última ativação
            button_press_count_b++;   // Incrementa o contador de pressões
        }
    }
}


int main(){
    stdio_init_all(); // Inicializa a comunicação serial
    
    // Configura os pinos dos botões como entrada com pull-up
    gpio_init(BUTTON_PIN_A);
    gpio_set_dir(BUTTON_PIN_A, GPIO_IN);
    gpio_pull_up(BUTTON_PIN_A);

    gpio_init(BUTTON_PIN_B);
    gpio_set_dir(BUTTON_PIN_B, GPIO_IN);
    gpio_pull_up(BUTTON_PIN_B);

    // Configura interrupções para os botões nas bordas de subida e descida
    gpio_set_irq_enabled_with_callback(BUTTON_PIN_A, GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL, true, &gpio_irq_handler);
    gpio_set_irq_enabled_with_callback(BUTTON_PIN_B, GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL, true, &gpio_irq_handler);

    last_press_time_a = get_absolute_time();
    last_press_time_b = get_absolute_time();

    while(true){
        if(button_press_count_a > 0){
            printf("Botao A\n");
            button_press_count_a = 0;
        }
        if(button_press_count_b > 0){
            printf("Botao B\n");
            button_press_count_b = 0;
        }
        sleep_ms(100);
    }
    return 0;
}