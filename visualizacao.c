// visualizacao.c - Módulo de visualização
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "retangulos.h"

void clear_screen(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void display_world(World *world) {
    char plane[PLANE_HEIGHT][PLANE_WIDTH + 1];
    
    // Inicializa o plano vazio
    for (int y = 0; y < PLANE_HEIGHT; y++) {
        for (int x = 0; x < PLANE_WIDTH; x++) {
            plane[y][x] = ' ';
        }
        plane[y][PLANE_WIDTH] = '\0';
    }
    
    // Preenche o interior e desenha os contornos dos retângulos
    for (int i = 0; i < world->count; i++) {
        Rectangle *rect = &world->rectangles[i];
        
        // Desenha as bordas horizontais (topo e base)
        for (int x = 0; x < rect->length; x++) {
            // Topo
            int array_y_top = PLANE_HEIGHT - 1 - (rect->y + rect->height - 1 - 1);
            int array_x = rect->x + x - 1;
            if (array_y_top >= 0 && array_y_top < PLANE_HEIGHT && 
                array_x >= 0 && array_x < PLANE_WIDTH) {
                plane[array_y_top][array_x] = 'x';
            }
            
            // Base
            int array_y_bottom = PLANE_HEIGHT - 1 - (rect->y - 1);
            if (array_y_bottom >= 0 && array_y_bottom < PLANE_HEIGHT && 
                array_x >= 0 && array_x < PLANE_WIDTH) {
                plane[array_y_bottom][array_x] = 'x';
            }
        }
        
        // Desenha as bordas verticais (esquerda e direita)
        for (int y = 0; y < rect->height; y++) {
            // Esquerda
            int array_y = PLANE_HEIGHT - 1 - (rect->y + y - 1);
            int array_x_left = rect->x - 1;
            if (array_y >= 0 && array_y < PLANE_HEIGHT && 
                array_x_left >= 0 && array_x_left < PLANE_WIDTH) {
                plane[array_y][array_x_left] = 'x';
            }
            
            // Direita
            int array_x_right = rect->x + rect->length - 1 - 1;
            if (array_y >= 0 && array_y < PLANE_HEIGHT && 
                array_x_right >= 0 && array_x_right < PLANE_WIDTH) {
                plane[array_y][array_x_right] = 'x';
            }
        }
        
        // Preenche o interior com "+" e adiciona o ID aleatório
        int id_placed = 0; // Flag para verificar se o ID foi colocado
        
        // Determinar uma posição específica para o ID (centro do retângulo)
        int center_y = rect->height / 2;
        int center_x = rect->length / 2;
        
        for (int y = 1; y < rect->height - 1; y++) {
            for (int x = 1; x < rect->length - 1; x++) {
                int array_y = PLANE_HEIGHT - 1 - (rect->y + y - 1);
                int array_x = rect->x + x - 1;
                
                if (array_y >= 0 && array_y < PLANE_HEIGHT && 
                    array_x >= 0 && array_x < PLANE_WIDTH) {
                    
                    // Coloca o ID no centro do retângulo
                    if (!id_placed && y == center_y && x == center_x) {
                        // Coloca o ID aleatório (0-9)
                        plane[array_y][array_x] = '0' + rect->random_id;
                        id_placed = 1;
                    } else {
                        // Preenche com "+"
                        plane[array_y][array_x] = '+';
                    }
                }
            }
        }
        
        // Se depois de percorrer todo o interior, ainda não colocou o ID
        // (pode acontecer em retângulos muito pequenos ou se o centro estiver fora dos limites)
        if (!id_placed) {
            // Tenta colocar em qualquer posição válida
            for (int y = 1; y < rect->height - 1 && !id_placed; y++) {
                for (int x = 1; x < rect->length - 1 && !id_placed; x++) {
                    int array_y = PLANE_HEIGHT - 1 - (rect->y + y - 1);
                    int array_x = rect->x + x - 1;
                    
                    if (array_y >= 0 && array_y < PLANE_HEIGHT && 
                        array_x >= 0 && array_x < PLANE_WIDTH) {
                        plane[array_y][array_x] = '0' + rect->random_id;
                        id_placed = 1;
                        break;
                    }
                }
            }
        }
    }
    
    // Mostra o plano
    for (int y = 0; y < PLANE_HEIGHT; y++) {
        printf("%s|\n", plane[y]);
    }
    
    // Desenha a linha inferior
    for (int x = 0; x < PLANE_WIDTH; x++) {
        printf("-");
    }
    printf("|\n");
}