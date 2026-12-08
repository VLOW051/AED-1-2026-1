#ifndef EQUIPES_H
#define EQUIPES_H

#include "entidades.h"

// no da fila encadeada que guarda o ponteiro da equipe
typedef struct NoFila {
    Equipe *equipe;          
    struct NoFila *proximo;  
} NoFila;

// estrutura de controle da fila FIFO 
typedef struct {
    NoFila *inicio;  
    NoFila *fim;     
    int tamanho;     
} FilaEquipes;


FilaEquipes* criar_fila_equipes();
Equipe* criar_equipe(const char *nome, TipoEquipe tipo);
void enfileirar_equipe(FilaEquipes *fila, Equipe *eq);
Equipe* desenfileirar_equipe(FilaEquipes *fila);
int despachar_chamado(FilaEquipes *fila, Chamado *chamado);
void listar_equipes_disponiveis(FilaEquipes *fila);
void liberar_fila_equipes(FilaEquipes *fila);

#endif