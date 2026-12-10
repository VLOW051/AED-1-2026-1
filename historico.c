#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "historico.h"

// cria a lista de historico vazia na memoria
ListaHistorico* criar_historico() {
    ListaHistorico *hist = (ListaHistorico*) malloc(sizeof(ListaHistorico));
    if (hist == NULL) return NULL;

    hist->inicio = NULL;
    hist->fim = NULL;
    hist->atual = NULL;
    hist->total = 0;

    return hist;
}

// encerra o chamado que estava com a equipe, atualiza status e joga no historico
int encerrar_chamado(ListaHistorico *hist, Equipe *eq, Instalacao *inst, StatusChamado status_final) {
    if (hist == NULL || eq == NULL || eq->chamado_atual == NULL) return 0;

    // so aceita encerrar como concluido e=ou cancelado
    if (status_final != CONCLUIDO && status_final != CANCELADO) {
        printf("Status final invalido para encerramento!\n");
        return 0;
    }

    // pega o chamado que tava com a equipe e desvincula ela
    Chamado *c = eq->chamado_atual;
    c->status = status_final;

    // se concluiu, devolve energia pra instalacao
    if (inst != NULL && status_final == CONCLUIDO) {
        inst->status = COM_ENERGIA;
    }

    // libera a equipe do atendimento atual 
    eq->chamado_atual = NULL;
    eq->status = DISPONIVEL;

    // cria o no da lista duplamente encadeada
    NoHistorico *novo = (NoHistorico*) malloc(sizeof(NoHistorico));
    if (novo == NULL) return 0;

    novo->chamado = c;
    novo->proximo = NULL;
    novo->anterior = hist->fim; // aponta pro antigo ultimo

    // insere no final da lista
    if (hist->fim == NULL) {
        hist->inicio = novo;
        hist->fim = novo;
    } else {
        hist->fim->proximo = novo;
        hist->fim = novo;
    }

    // posiciona o cursor de navegacao no registro recem adicionado
    hist->atual = novo;
    hist->total++;

    printf("Chamado #%d encerrado como %s.\n",
           c->id, status_final == CONCLUIDO ? "CONCLUIDO" : "CANCELADO");

    return 1;
}

// move o cursor para o proximo chamado no historico (frente)
NoHistorico* avancar_historico(ListaHistorico *hist) {
    if (hist == NULL || hist->atual == NULL) return NULL;

    if (hist->atual->proximo != NULL) {
        hist->atual = hist->atual->proximo;
    } else {
        printf("Ja esta no ultimo chamado do historico.\n");
    }

    return hist->atual;
}

// move o cursor para o chamado anterior no historico (tras)
NoHistorico* voltar_historico(ListaHistorico *hist) {
    if (hist == NULL || hist->atual == NULL) return NULL;

    if (hist->atual->anterior != NULL) {
        hist->atual = hist->atual->anterior;
    } else {
        printf("Ja esta no primeiro chamado do historico.\n");
    }

    return hist->atual;
}

// imprime os detalhes de um unico no do historico
void exibir_no_historico(NoHistorico *no) {
    if (no == NULL || no->chamado == NULL) {
        printf("Nenhum registro selecionado no historico.\n");
        return;
    }

    Chamado *c = no->chamado;
    printf("ID: %d | UC: %d | Tipo: %d | Urgencia: %d | Equipe: %s | Status: %s\n",
           c->id,
           c->uc_instalacao,
           c->tipo,
           c->urgencia,
           c->nome_equipe[0] != '\0' ? c->nome_equipe : "N/A",
           c->status == CONCLUIDO ? "CONCLUIDO" : "CANCELADO");
}

// lista todos os chamados encerrados do inicio ao fim
void listar_historico_completo(ListaHistorico *hist) {
    if (hist == NULL || hist->inicio == NULL) {
        printf("Historico vazio.\n");
        return;
    }

    NoHistorico *aux = hist->inicio;
    while (aux != NULL) {
        exibir_no_historico(aux);
        aux = aux->proximo;
    }
}

// libera todos os nos e os chamados encerrados no fim do programa
void liberar_historico(ListaHistorico *hist) {
    if (hist == NULL) return;

    NoHistorico *aux = hist->inicio;
    while (aux != NULL) {
        NoHistorico *prox = aux->proximo;
        free(aux->chamado); 
        free(aux);          
        aux = prox;
    }

    free(hist);
}