#ifndef INSTALACAO_H
#define INSTALACAO_H

#include "entidades.h"

// Definição da Árvore Binária de Busca
typedef struct NoABB {
    Instalacao *instalacao;
    struct NoABB *esquerda;
    struct NoABB *direita;
} NoABB;

// Protótipos das funções
Instalacao* criar_instalacao(int uc, const char *nome, TipoInstalacao tipo);
NoABB* criar_no_abb(Instalacao *inst);
NoABB* inserir_abb(NoABB *raiz, Instalacao *inst);
Instalacao* buscar_abb(NoABB *raiz, int uc);
int listar_sem_energia_abb(NoABB *raiz);
void liberar_abb(NoABB *raiz);

#endif