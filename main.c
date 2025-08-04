// main.c - Módulo principal
#include <stdio.h>
#include <stdlib.h>
#include <time.h> // Para inicializar o gerador de números aleatórios
#include "retangulos.h"

int main(void) {
    // Inicializar o gerador de números aleatórios de forma mais segura
    // Usamos apenas time() como seed para evitar problemas de portabilidade
    unsigned int seed = (unsigned int)time(NULL);
    srand(seed);
    
    World world;
    init_world(&world);
    
    printf("Sistema de Manipulacao de Retangulos - E-folio B\n");
    printf("===============================================\n");
    printf("Mundo com retangulos preenchidos com '+' e IDs aleatorios\n");
    printf("Máximo de %d retângulos permitidos\n", MAX_RECTANGLES);
    
    char choice;
    printf("Escolha uma opcao:\n");
    printf("1 - Executar exemplo de teste\n");
    printf("2 - Modo interativo\n");
    printf("Opcao: ");
    scanf("%c", &choice);
    getchar(); // Limpa o buffer
    
    if (choice == '1') {
        teste_examplo(&world);
    } else {
        process_commands(&world);
    }
    
    printf("\nPrograma finalizado.\n");
    return 0;
}