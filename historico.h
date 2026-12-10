#ifndef HISTORICO_H
#define HISTORICO_H

#include "entidades.h"

// no da lista duplamente encadeada (anda pra frente e pra tras)
typedef struct NoHistorico {
    Chamado *chamado;              
    struct NoHistorico *anterior;  
    struct NoHistorico *proximo;   
} NoHistorico;

// estrutura que controla o historico e o ponteiro de navegacao atual
typedef struct {
    NoHistorico *inicio; 
    NoHistorico *fim;    
    NoHistorico *atual;  
    int total;           
} ListaHistorico;


ListaHistorico* criar_historico();
int encerrar_chamado(ListaHistorico *hist, Equipe *eq, Instalacao *inst, StatusChamado status_final);
NoHistorico* avancar_historico(ListaHistorico *hist);
NoHistorico* voltar_historico(ListaHistorico *hist);
void exibir_no_historico(NoHistorico *no);
void listar_historico_completo(ListaHistorico *hist);
void liberar_historico(ListaHistorico *hist);

#endif