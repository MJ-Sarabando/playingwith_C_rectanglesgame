// analise.c - Módulo de análise de comandos
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "retangulos.h"

int parse_command(char *input, World *world) {
    char command[20];
    int x, y, l, h, p;
    
    // Remove o \n do final da string
    input[strcspn(input, "\n")] = 0;
    
    if (sscanf(input, "%s", command) != 1) {
        return 0;
    }
    
    if (strcmp(command, "create") == 0) {
        if (sscanf(input, "create %d,%d+%d,%d", &x, &y, &l, &h) == 4) {
            return adicionar_retangulo(world, x, y, l, h);
        }
    } else if (strcmp(command, "moveright") == 0) {
        if (sscanf(input, "moveright %d,%d+%d", &x, &y, &p) == 3) {
            return mover_rectangulo_direita(world, x, y, p);
        }
    } else if (strcmp(command, "moveleft") == 0) {
        if (sscanf(input, "moveleft %d,%d+%d", &x, &y, &p) == 3) {
            return mover_rectangulo_esquerda(world, x, y, p);
        }
    } else if (strcmp(command, "delete") == 0) {
        if (sscanf(input, "delete %d,%d", &x, &y) == 2) {
            return apagar_retangulo(world, x, y);
        }
    }
    
    printf("Erro: Comando invalido ou formato incorreto.\n");
    printf("Formatos corretos:\n");
    printf("- create x,y+l,h\n");
    printf("- moveright x,y+p\n");
    printf("- moveleft x,y+p\n");
    printf("- delete x,y\n");
    return 0;
}

void process_commands(World *world) {
    char input[100];
    
    printf("\nComandos disponiveis:\n");
    printf("- create x,y+l,h\n");
    printf("- moveright x,y+p\n");
    printf("- moveleft x,y+p\n");
    printf("- delete x,y\n");      // Novo comando
    printf("- exit (para sair)\n\n");
    
    while (1) {
        printf("Digite um comando: ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        if (strncmp(input, "exit", 4) == 0) {
            break;
        }
        
        if (parse_command(input, world)) {
            printf("\nEstado atual do mundo:\n");
            display_world(world);
            printf("\n");
        }
    }
}

// função teste_examplo para testar o programa
void teste_examplo(World *world) {
    clear_screen();
    printf("Executando exemplo de teste...\n\n");
    
    // Limpar buffer de entrada
    fflush(stdin);
    
    // create 1,3+12,5
    printf("1. create 1,3+12,5\n");
    adicionar_retangulo(world, 1, 3, 12, 5);
    display_world(world);
    
    // Pausa para visualização
    printf("\nPressione Enter para continuar...");
    getchar();
    clear_screen();
    
    // create 9,6+11,3
    printf("2. create 9,6+11,3\n");
    adicionar_retangulo(world, 9, 6, 11, 3);
    display_world(world);
    
    printf("\nPressione Enter para continuar...");
    getchar();
    clear_screen();
    
    // create 18,10+6,3
    printf("3. create 18,10+6,3\n");
    adicionar_retangulo(world, 18, 10, 6, 3);
    display_world(world);
    
    printf("\nPressione Enter para continuar...");
    getchar();
    clear_screen();
    
    // moveleft 12,7+3
    printf("4. moveleft 12,7+3\n");
    mover_rectangulo_esquerda(world, 12, 7, 3);
    display_world(world);
    
    printf("\nPressione Enter para continuar...");
    getchar();
    clear_screen();
    
    // Exemplo adicional do enunciado
    printf("5. create 5,6+12,3\n");
    adicionar_retangulo(world, 5, 6, 12, 3);
    display_world(world);
    
    printf("\nPressione Enter para continuar...");
    getchar();
    clear_screen();
    
    printf("6. create 22,10+6,9\n");
    adicionar_retangulo(world, 22, 10, 6, 9);
    display_world(world);
    
    printf("\nPressione Enter para continuar...");
    getchar();
    clear_screen();
    
    printf("7. create 21,12+6,7\n");
    adicionar_retangulo(world, 21, 12, 6, 7);
    display_world(world);
    
    printf("\nPressione Enter para continuar...");
    getchar();
    clear_screen();
    
    printf("8. moveleft 23,11+2\n");
    mover_rectangulo_esquerda(world, 23, 11, 2);
    display_world(world);
    
    printf("\nPressione Enter para continuar...");
    getchar();
    clear_screen();
    
    printf("9. moveright 10,8+2\n");
    mover_rectangulo_direita(world, 10, 8, 2);
    display_world(world);
    
    printf("\nPressione Enter para continuar...");
    getchar();
    clear_screen();
    
    printf("10. delete 23,2\n");
    apagar_retangulo(world, 23, 2);
    display_world(world);
    
    printf("\nExemplo de teste concluido. Pressione Enter para voltar...");
    getchar();
    clear_screen();
}