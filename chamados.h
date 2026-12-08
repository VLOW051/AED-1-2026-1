#ifndef CHAMADOS_H
#define CHAMADOS_H 
#include "entidades.h" 

// min-heap, porque como a prioridade 1 é a maior, ordena em ordem crescente
typedef struct {
    Chamado **vetor;    
    int tamanho;        
    int capacidade;    
    int proximo_id;     
    int contador_tempo; 
}FilaPrioridade;

FilaPrioridade* criar_fila_prioridade(int capacidade_inicial);
Chamado* criar_chamado(FilaPrioridade *fp, Instalacao *inst, TipoChamado tipo);
int inserir_chamado(FilaPrioridade *fp, Chamado *novo);
Chamado* remover_proximo_chamado(FilaPrioridade *fp);
void listar_chamados_abertos(FilaPrioridade *fp);
void liberar_fila_prioridade(FilaPrioridade *fp);

#endif 