#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chamados.h"

// decide quem tem prioridade maior
static int tem_maior_prioridade(Chamado *a, Chamado *b) {
    
    if (a->urgencia != b->urgencia) {
        return a->urgencia < b->urgencia;
    }
    
    return a->ordem_chegada < b->ordem_chegada;
}

// funcao auxiliar pra trocar dois ponteiros de lugar no vetor
static void trocar(Chamado **a, Chamado **b) {
    Chamado *temp = *a;
    *a = *b;
    *b = temp;
}

// sobe o chamado no heap ate achar o lugar certo dele (complexidade O(log n))
static void subir_heap(FilaPrioridade *fp, int indice) {
    while (indice > 0) {
        int pai = (indice - 1) / 2; // formula pra achar o pai no vetor

        // se o filho for mais urgente que o pai, troca os dois
        if (tem_maior_prioridade(fp->vetor[indice], fp->vetor[pai])) {
            trocar(&fp->vetor[indice], &fp->vetor[pai]);
            indice = pai; 
        } else {
            break; // ja ta ordenado, para aqui
        }
    }
}

// desce o chamado no heap depois que a raiz sai (complexidade O(log n))
static void descer_heap(FilaPrioridade *fp, int indice) {
    while (1) {
        int maior_prio = indice;
        int esq = 2 * indice + 1; 
        int dir = 2 * indice + 2; 

        // ve se o filho da esquerda existe e eh mais urgente
        if (esq < fp->tamanho && tem_maior_prioridade(fp->vetor[esq], fp->vetor[maior_prio])) {
            maior_prio = esq;
        }

        // ve se o filho da direita existe e eh mais urgente que o anterior
        if (dir < fp->tamanho && tem_maior_prioridade(fp->vetor[dir], fp->vetor[maior_prio])) {
            maior_prio = dir;
        }

        // se algum filho ganhou do pai, troca e continua descendo
        if (maior_prio != indice) {
            trocar(&fp->vetor[indice], &fp->vetor[maior_prio]);
            indice = maior_prio;
        } else {
            break; // pai ja eh mais urgente que os filhos, acabou
        }
    }
}

// cria a estrutura da fila de prioridade na memoria
FilaPrioridade* criar_fila_prioridade(int capacidade_inicial) {
    FilaPrioridade *fp = (FilaPrioridade*) malloc(sizeof(FilaPrioridade));
    if (fp == NULL) return NULL;

    // aloca espaco so pros ponteiros, os chamados sao alocados separados
    fp->vetor = (Chamado**) malloc(sizeof(Chamado*) * capacidade_inicial);
    if (fp->vetor == NULL) {
        free(fp);
        return NULL;
    }

    fp->tamanho = 0; // comeca vazia
    fp->capacidade = capacidade_inicial;
    fp->proximo_id = 1;
    fp->contador_tempo = 1;
    return fp;
}

// cria o chamado na memoria e ja calcula a urgencia
Chamado* criar_chamado(FilaPrioridade *fp, Instalacao *inst, TipoChamado tipo) {
    if (fp == NULL || inst == NULL) return NULL;

    Chamado *novo = (Chamado*) malloc(sizeof(Chamado));
    if (novo == NULL) return NULL;

    // preenche os dados basicos
    novo->id = fp->proximo_id++;
    novo->uc_instalacao = inst->uc;
    novo->tipo = tipo;
    novo->ordem_chegada = fp->contador_tempo++; // marca a hora que chegou
    strcpy(novo->nome_equipe, ""); // ainda nao tem equipe
    novo->status = ABERTO;

    // regra da urgencia
    if (tipo == FIO_CAIDO || tipo == POSTE_DANIFICADO) {
        novo->urgencia = 1;
    } else if (inst->tipo == SERVICO_ESSENCIAL) {
        novo->urgencia = 2;
    } else {
        novo->urgencia = 3;
    }

    // ja muda o status da instalacao direto pelo ponteiro
    inst->status = SEM_ENERGIA;

    return novo;
}

// coloca o chamado no heap e organiza
int inserir_chamado(FilaPrioridade *fp, Chamado *novo) {
    if (fp == NULL || novo == NULL) return 0;

    // regra do trabalho: nao pode abrir chamado repetido pra mesma UC
    for (int i = 0; i < fp->tamanho; i++) {
        if (fp->vetor[i]->uc_instalacao == novo->uc_instalacao) {
            printf("Ja existe um chamado aberto para a UC %d!\n", novo->uc_instalacao);
            return 0;
        }
    }

    // se encheu o vetor, dobra o tamanho com realloc
    if (fp->tamanho == fp->capacidade) {
        int nova_cap = fp->capacidade * 2;
        Chamado **temp = (Chamado**) realloc(fp->vetor, sizeof(Chamado*) * nova_cap);
        if (temp == NULL) return 0;
        fp->vetor = temp;
        fp->capacidade = nova_cap;
    }

    // bota no final do vetor e sobe ate a posicao certa
    fp->vetor[fp->tamanho] = novo;
    subir_heap(fp, fp->tamanho);
    fp->tamanho++;

    return 1;
}

// tira e devolve o chamado mais urgente (raiz do heap) pra mandar pra equipe
Chamado* remover_proximo_chamado(FilaPrioridade *fp) {
    if (fp == NULL || fp->tamanho == 0) return NULL;

    // o mais urgente sempre ta no indice 0
    Chamado *mais_urgente = fp->vetor[0];

    // joga o ultimo elemento pra raiz e desce ele pra reorganizar o heap
    fp->tamanho--;
    if (fp->tamanho > 0) {
        fp->vetor[0] = fp->vetor[fp->tamanho];
        descer_heap(fp, 0);
    }

    // nao dou free aqui porque esse ponteiro vai pra equipe atender
    return mais_urgente;
}

// mostra os chamados que estao esperando na fila
void listar_chamados_abertos(FilaPrioridade *fp) {
    if (fp == NULL || fp->tamanho == 0) {
        printf("Nenhum chamado aguardando atendimento.\n");
        return;
    }

    for (int i = 0; i < fp->tamanho; i++) {
        Chamado *c = fp->vetor[i];
        printf("ID: %d | UC: %d | Urgencia: %d | Chegada: %d\n",
               c->id, c->uc_instalacao, c->urgencia, c->ordem_chegada);
    }
}

// limpa tudo da memoria no final do programa
void liberar_fila_prioridade(FilaPrioridade *fp) {
    if (fp == NULL) return;

    // libera os chamados que ainda ficaram presos na fila
    for (int i = 0; i < fp->tamanho; i++) {
        free(fp->vetor[i]);
    }

    free(fp->vetor);
    free(fp);
}