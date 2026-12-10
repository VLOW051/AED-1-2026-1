#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "equipes.h"

// cria a estrutura de controle da fila vazia na memoria
FilaEquipes* criar_fila_equipes() {
    FilaEquipes *fila = (FilaEquipes*) malloc(sizeof(FilaEquipes));
    if (fila == NULL) return NULL;

    // inicio e fim comecam NULL porque nao tem ninguem na fila ainda
    fila->inicio = NULL;
    fila->fim = NULL;
    fila->tamanho = 0;

    return fila;
}

// cria a equipe na memoria uma unica vez (alocacao unica)
Equipe* criar_equipe(const char *nome, TipoEquipe tipo) {
    Equipe *nova = (Equipe*) malloc(sizeof(Equipe));
    if (nova == NULL) return NULL;

    strcpy(nova->nome, nome);
    nova->tipo = tipo;
    nova->status = DISPONIVEL;   
    nova->chamado_atual = NULL;  

    return nova;
}

// coloca a equipe no final da fila (complexidade O(1) porque tenho ponteiro pro fim)
void enfileirar_equipe(FilaEquipes *fila, Equipe *eq) {
    if (fila == NULL || eq == NULL) return;

    // cria o no que vai carregar o ponteiro da equipe
    NoFila *novo_no = (NoFila*) malloc(sizeof(NoFila));
    if (novo_no == NULL) return;

    novo_no->equipe = eq;
    novo_no->proximo = NULL; // como vai pro fim, nao tem ninguem depois dele

    // garante que a equipe esta marcada como livre ao entrar na fila
    eq->status = DISPONIVEL;
    eq->chamado_atual = NULL;

    // se a fila tava vazia, inicio e fim apontam pro novo no
    if (fila->fim == NULL) {
        fila->inicio = novo_no;
        fila->fim = novo_no;
    } else {
        // se ja tinha gente, o antigo ultimo aponta pro novo e atualiza o fim
        fila->fim->proximo = novo_no;
        fila->fim = novo_no;
    }

    fila->tamanho++;
}

// tira a equipe mais antiga da frente da fila (complexidade O(1))
Equipe* desenfileirar_equipe(FilaEquipes *fila) {
    if (fila == NULL || fila->inicio == NULL) return NULL;

    // pega o primeiro no da fila
    NoFila *no_removido = fila->inicio;
    Equipe *eq = no_removido->equipe;

    // anda o inicio pro proximo da fila
    fila->inicio = no_removido->proximo;

    // se a fila ficou vazia agora, zera o ponteiro fim tambem
    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }

    // dou free SO no no da fila, a equipe continua viva na memoria!
    free(no_removido);
    fila->tamanho--;

    return eq;
}

// junta a equipe livre ha mais tempo com o chamado mais urgente
int despachar_chamado(FilaEquipes *fila, Chamado *chamado) {
    if (fila == NULL || chamado == NULL) return 0;

    // tira a primeira equipe disponivel da fila FIFO
    Equipe *eq = desenfileirar_equipe(fila);
    if (eq == NULL) {
        printf("Nenhuma equipe disponivel no momento!\n");
        return 0;
    }

    // vincula os dois pelos ponteiros e atualiza os status
    eq->status = EM_ATENDIMENTO;
    eq->chamado_atual = chamado;

    chamado->status = CHAMADO_EM_ATENDIMENTO;
    strcpy(chamado->nome_equipe, eq->nome);

    printf("Despacho feito: %s saiu para atender o chamado #%d (UC %d)\n",
           eq->nome, chamado->id, chamado->uc_instalacao);

    return 1;
}

// mostra todas as equipes livres na ordem em que vao sair
void listar_equipes_disponiveis(FilaEquipes *fila) {
    if (fila == NULL || fila->inicio == NULL) {
        printf("Nenhuma equipe disponivel na fila.\n");
        return;
    }

    NoFila *atual = fila->inicio;
    while (atual != NULL) {
        printf("Equipe: %s | Tipo: %s\n",
               atual->equipe->nome,
               atual->equipe->tipo == LINHA_VIVA ? "Linha Viva" : "Rede");
        atual = atual->proximo;
    }
}

// limpa os nos e as equipes da memoria no final do programa
void liberar_fila_equipes(FilaEquipes *fila) {
    if (fila == NULL) return;

    NoFila *atual = fila->inicio;
    while (atual != NULL) {
        NoFila *prox = atual->proximo;
        free(atual->equipe); 
        free(atual);         
        atual = prox;
    }

    free(fila);
}