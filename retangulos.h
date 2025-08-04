// retangulos.h - Definições e protótipos
#ifndef RETANGULOS_H
#define RETANGULOS_H

#include <time.h> // Para a geração de números aleatórios

#define MAX_RECTANGLES 10 // Modificado para 10 conforme solicitado
#define PLANE_WIDTH 80
#define PLANE_HEIGHT 25

typedef struct {
    int x, y;     // Coordenadas do canto inferior esquerdo
    int length;   // Comprimento
    int height;   // Altura
    int id;       // Identificador único interno
    int random_id; // Identificador aleatório de 0 a 9
} Rectangle;

typedef struct {
    Rectangle rectangles[MAX_RECTANGLES];
    int count;
    int next_id;
    int collision_detected; // Flag para indicar se houve colisão
    int collision_id1; // ID do primeiro retângulo na colisão
    int collision_id2; // ID do segundo retângulo na colisão
} World;

// Protótipos das funções do módulo de controlo
void init_world(World *world);
int adicionar_retangulo(World *world, int x, int y, int length, int height);
int mover_rectangulo_direita(World *world, int x, int y, int positions);
int mover_rectangulo_esquerda(World *world, int x, int y, int positions);
void gravidade(World *world);
int find_rectangle_containing_point(World *world, int x, int y);
int verificar_colisao(World *world, Rectangle *rect, int except_id);
int apagar_retangulo(World *world, int x, int y); // Nova função
void verificarColisaoLateral(World *world); // Nova função
void alertaColisaoLateral(World *world); // Nova função

// Protótipos das funções do módulo de visualização
void display_world(World *world);
void clear_screen(void);

// Protótipos das funções do módulo de análise
int parse_command(char *input, World *world);
void process_commands(World *world);
void teste_examplo(World *world);

#endif