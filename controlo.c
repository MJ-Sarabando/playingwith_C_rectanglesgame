// controlo.c - Módulo de controlo das posições
#include <stdio.h>
#include <stdlib.h>
#include <time.h> // Para a geração de números aleatórios
#include "retangulos.h"

void init_world(World *world) {
    world->count = 0;
    world->next_id = 1;
    world->collision_detected = 0;
    world->collision_id1 = -1;
    world->collision_id2 = -1;
    
    // A inicialização do gerador de números aleatórios foi movida para main.c
    // para garantir que só seja inicializado uma vez no início do programa
}

int find_rectangle_containing_point(World *world, int x, int y) {
    for (int i = 0; i < world->count; i++) {
        Rectangle *rect = &world->rectangles[i];
        if (x >= rect->x && x < rect->x + rect->length &&
            y >= rect->y && y < rect->y + rect->height) {
            return i;
        }
    }
    return -1;
}

int verificar_colisao(World *world, Rectangle *rect, int except_id) {
    for (int i = 0; i < world->count; i++) {
        if (world->rectangles[i].id == except_id) continue;
        
        Rectangle *other = &world->rectangles[i];
        
        // Verifica sobreposição horizontal
        if (rect->x < other->x + other->length && rect->x + rect->length > other->x) {
            // Verifica sobreposição vertical
            if (rect->y < other->y + other->height && rect->y + rect->height > other->y) {
                return 1;
            }
        }
    }
    return 0;
}

// Função para verificar se há colisão lateral entre retângulos
void verificarColisaoLateral(World *world) {
    world->collision_detected = 0;
    
    for (int i = 0; i < world->count; i++) {
        Rectangle *rect1 = &world->rectangles[i];
        
        for (int j = i + 1; j < world->count; j++) {
            Rectangle *rect2 = &world->rectangles[j];
            
            // Verifica se as faces verticais estão em contato
            if ((rect1->x + rect1->length == rect2->x || rect2->x + rect2->length == rect1->x) &&
                !(rect1->y >= rect2->y + rect2->height || rect2->y >= rect1->y + rect1->height)) {
                world->collision_detected = 1;
                world->collision_id1 = rect1->random_id;
                world->collision_id2 = rect2->random_id;
                return; // Retorna ao encontrar a primeira colisão
            }
        }
    }
}

// Função para alertar sobre colisão lateral
void alertaColisaoLateral(World *world) {
    if (world->collision_detected) {
        printf("Colisao lateral detetada entre os retangulos %d e %d.\n", 
               world->collision_id1, world->collision_id2);
    }
}

void gravidade(World *world) {
    int changed;
    do {
        changed = 0;
        for (int i = 0; i < world->count; i++) {
            Rectangle *rect = &world->rectangles[i];
            if (rect->y > 1) {
                // Tenta mover para baixo
                rect->y--;
                if (verificar_colisao(world, rect, rect->id)) {
                    // Se houver colisão, reverte
                    rect->y++;
                } else {
                    changed = 1;
                }
            }
        }
    } while (changed);
}

int adicionar_retangulo(World *world, int x, int y, int length, int height) {
    if (world->count >= MAX_RECTANGLES) {
        printf("Erro: Numero maximo de retangulos atingido (%d).\n", MAX_RECTANGLES);
        return 0;
    }
    
    if (x < 1 || x + length - 1 > PLANE_WIDTH || y < 1 || y + height - 1 > PLANE_HEIGHT) {
        printf("Erro: Retangulo fora dos limites do plano.\n");
        return 0;
    }
    
    // Gerar ID aleatório garantindo unicidade (quando possível)
    int random_id;
    int id_exists;
    do {
        id_exists = 0;
        random_id = rand() % 10;
        
        // Adicionar mais variabilidade
        random_id = (random_id + (x * y) % 10) % 10;
        
        // Verificar se este ID já existe
        for (int i = 0; i < world->count; i++) {
            if (world->rectangles[i].random_id == random_id) {
                id_exists = 1;
                break;
            }
        }
        
        // Se todos os IDs possíveis (0-9) já estiverem em uso, aceitar repetições
        if (world->count >= 10) {
            id_exists = 0;  // Forçar saída do loop
        }
    } while (id_exists);
    
    Rectangle new_rect = {x, y, length, height, world->next_id++, random_id};
    
    if (verificar_colisao(world, &new_rect, -1)) {
        printf("Erro: Retangulo sobrepor-se-ia a outro existente.\n");
        return 0;
    }
    
    world->rectangles[world->count++] = new_rect;
    gravidade(world);
    
    printf("Retangulo criado com sucesso (ID: %d).\n", random_id);
    return 1;
}

int mover_rectangulo_direita(World *world, int x, int y, int positions) {
    int idx = find_rectangle_containing_point(world, x, y);
    if (idx == -1) {
        printf("Erro: Nenhum retangulo encontrado nas coordenadas especificadas.\n");
        return 0;
    }
    
    Rectangle *rect = &world->rectangles[idx];
    int new_x = rect->x + positions;
    
    if (new_x + rect->length - 1 > PLANE_WIDTH) {
        printf("Erro: Movimento resultaria num retangulo fora dos limites.\n");
        return 0;
    }
    
    // Cria retângulo temporário para testar colisão
    Rectangle temp = *rect;
    temp.x = new_x;
    
    if (verificar_colisao(world, &temp, rect->id)) {
        printf("Erro: Movimento resultaria em colisao.\n");
        return 0;
    }
    
    rect->x = new_x;
    gravidade(world);
    
    // Verificar colisão lateral após o movimento e gravidade
    verificarColisaoLateral(world);
    
    printf("Retangulo movido com sucesso.\n");
    
    // Alertar sobre colisão lateral se existir
    alertaColisaoLateral(world);
    
    return 1;
}

int mover_rectangulo_esquerda(World *world, int x, int y, int positions) {
    int idx = find_rectangle_containing_point(world, x, y);
    if (idx == -1) {
        printf("Erro: Nenhum retangulo encontrado nas coordenadas especificadas.\n");
        return 0;
    }
    
    Rectangle *rect = &world->rectangles[idx];
    int new_x = rect->x - positions;
    
    if (new_x < 1) {
        printf("Erro: Movimento resultaria em retangulo fora dos limites.\n");
        return 0;
    }
    
    // Cria retângulo temporário para testar colisão
    Rectangle temp = *rect;
    temp.x = new_x;
    
    if (verificar_colisao(world, &temp, rect->id)) {
        printf("Erro: Movimento resultaria em colisao.\n");
        return 0;
    }
    
    rect->x = new_x;
    gravidade(world);
    
    // Verificar colisão lateral após o movimento e gravidade
    verificarColisaoLateral(world);
    
    printf("Retangulo movido com sucesso.\n");
    
    // Alertar sobre colisão lateral se existir
    alertaColisaoLateral(world);
    
    return 1;
}

// Função para apagar um retângulo
int apagar_retangulo(World *world, int x, int y) {
    int idx = find_rectangle_containing_point(world, x, y);
    if (idx == -1) {
        printf("Erro: Nenhum retangulo encontrado nas coordenadas especificadas.\n");
        return 0;
    }
    
    // Remover o retângulo movendo os outros para preencher o espaço
    for (int i = idx; i < world->count - 1; i++) {
        world->rectangles[i] = world->rectangles[i + 1];
    }
    
    world->count--;
    printf("Retangulo apagado com sucesso.\n");
    
    // Aplicar gravidade após a remoção
    gravidade(world);
    
    // Verificar colisão lateral após gravidade
    verificarColisaoLateral(world);
    
    // Alertar sobre colisão lateral se existir
    alertaColisaoLateral(world);
    
    return 1;
}