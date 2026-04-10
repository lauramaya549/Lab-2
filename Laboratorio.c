#include <stdio.h>   
#include <stdlib.h>  
#include <time.h>    
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

//Inputs 
#define PIN_R 34
#define PIN_G 35
#define PIN_START 13

//Outputs
//Filas
#define fila_1 23
#define fila_2 22
#define fila_3 21
#define fila_4 19
#define fila_5 18
#define fila_6 5
#define fila_7 1
#define fila_8 3

//Columnas
//Rojas
#define col_1_r 4
#define col_2_r 0
#define col_3_r 15
#define col_4_r 32
#define col_5_r 33
#define col_6_r 26
#define col_7_r 27
#define col_8_r 14

//Verdes
#define col_2_g 2
#define col_5_g 25
#define col_8_g 12

//Arreglos
int filas[8] = {fila_1, fila_2, fila_3, fila_4, fila_5, fila_6, fila_7, fila_8}; 
int col_rojas[8] = {col_1_r, col_2_r, col_3_r, col_4_r, col_5_r, col_6_r, col_7_r, col_8_r}; 
int col_verdes[3] = {col_2_g, col_5_g, col_8_g}; 
int tiempo[8] = {500, 800, 1000, 1700, 900, 600, 2000, 1200}; 

//Variable global
int estado = 0; 

//Funciones corregidas
void prender_fila(int fila){
    gpio_set_level(fila, 1);
}

void apagar_fila(int fila){
    gpio_set_level(fila, 0);
}

void prender_col_roja(int col){
    gpio_set_level(col, 1);
}

void apagar_col_roja(int col){
    gpio_set_level(col, 0);
}

void prender_col_verde(int col){
        gpio_set_level(col, 1);
    
}

void apagar_col_verde(int col){
        gpio_set_level(col, 0);
    
}

void app_main() {

    //Config outputs
    gpio_config_t out_cfg = {
        .pin_bit_mask = (1ULL << fila_1) | (1ULL << fila_2) | (1ULL << fila_3) |
                        (1ULL << fila_4) | (1ULL << fila_5) | (1ULL << fila_6) |
                        (1ULL << fila_7) | (1ULL << fila_8) | (1ULL << col_1_r) | (1ULL << col_2_r) | (1ULL << col_2_g) |
                        (1ULL << col_3_r) | (1ULL << col_4_r) | (1ULL << col_5_r) |
                        (1ULL << col_5_g) | (1ULL << col_6_r) | (1ULL << col_7_r) | (1ULL << col_8_r) | (1ULL << col_8_g),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE, 
    };
    gpio_config(&out_cfg);

    //Config inputs (asumes pull-up físico)
    gpio_config_t in_cfg = {
        .pin_bit_mask = (1ULL << PIN_R) | (1ULL << PIN_G) | (1ULL << PIN_START), 
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE, 
    };
    gpio_config(&in_cfg);

    srand(time(NULL)); 

    int n_tiempo = sizeof(tiempo) / sizeof(tiempo[0]);
    int n_filas = sizeof(filas) / sizeof(filas[0]);
    int n_col_rojas = sizeof(col_rojas) / sizeof(col_rojas[0]);
    int n_col_verdes = sizeof(col_verdes) / sizeof(col_verdes[0]);

    while(1){

        if(gpio_get_level(PIN_START) == 0 && estado == 0){
            int t = tiempo[rand() % n_tiempo];
            vTaskDelay(pdMS_TO_TICKS (t)); 
            
            int fila = filas[rand() % n_filas];
            int col_r = col_rojas[rand() % n_col_rojas]; 
            
            prender_fila(fila);
            prender_col_roja(col_r);
            vTaskDelay(pdMS_TO_TICKS (250));

            apagar_fila(fila);
            apagar_col_roja(col_r);

            estado = 1; 
        }

        if(gpio_get_level(PIN_R) == 0 && estado == 1){
            int t = tiempo[rand() % n_tiempo];
            vTaskDelay(pdMS_TO_TICKS (t));  
            
            int fila = filas[rand() % n_filas];
            int col_r = col_rojas[rand() % n_col_rojas];
            
            prender_fila(fila);
            prender_col_roja(col_r);
            vTaskDelay(pdMS_TO_TICKS (250));

            apagar_fila(fila);
            apagar_col_roja(col_r);
            estado = 2; 
        }

        if(estado == 2){
            if(gpio_get_level(PIN_R) == 0){

            int t = tiempo[rand() % n_tiempo];
            vTaskDelay(pdMS_TO_TICKS(t));  

            int fila = filas[rand() % n_filas];
            int col_g = col_verdes[2]; // Cambio

            prender_fila(fila);
            prender_col_verde(col_g);
            vTaskDelay(pdMS_TO_TICKS(250));

            apagar_fila(fila);
            apagar_col_verde(col_g);
            estado = 3; 
            }
        }

        if(gpio_get_level(PIN_G) == 0 && estado == 3){
            int t = tiempo[rand() % n_tiempo];
            vTaskDelay(pdMS_TO_TICKS (t));  
            
            int fila = filas[rand() % n_filas];
            int col_r = col_rojas[rand() % n_col_rojas];
            
            prender_fila(fila);
            prender_col_roja(col_r);
            vTaskDelay(pdMS_TO_TICKS (250));

            apagar_fila(fila);
            apagar_col_roja(col_r);
            estado = 4; 
        }

        if(gpio_get_level(PIN_R) == 0 && estado == 4){
            int t = tiempo[rand() % n_tiempo];
            vTaskDelay(pdMS_TO_TICKS (t));  
            
            int fila = filas[rand() % n_filas];
            int col_g = col_verdes[rand() % n_col_verdes]; 
            
            prender_fila(fila);
            prender_col_verde(col_g);
            vTaskDelay(pdMS_TO_TICKS (250));

            apagar_fila(fila);
            apagar_col_verde(col_g);
            estado = 5; 
        }

        if(gpio_get_level(PIN_R) == 0 && estado == 5){
        vTaskDelay(pdMS_TO_TICKS (250));
        gpio_set_level(fila_1, 1);
        gpio_set_level(fila_2, 1);
        gpio_set_level(fila_3, 1);
        gpio_set_level(fila_4, 1);
        gpio_set_level(fila_5, 1);
        gpio_set_level(fila_6, 1);
        gpio_set_level(fila_7, 1);
        gpio_set_level(fila_8, 1);

        gpio_set_level(col_5_g, 1);
        }
    }
