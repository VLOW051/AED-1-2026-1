#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "entidades.h"
#include "instalacao.h"

// criação da estrutura em si a ABB

NoABB* criar_no_abb(Instalacao *inst) {
   
   NoABB *novo_no = (NoABB*) malloc(sizeof(NoABB));

   if (novo_no == NULL) {
       printf("Erro: Falha ao alocar memoria para o no da ABB.\n");
       return NULL;
   }

   // ja crio os filhos NULL para evitar lixo

   novo_no->instalacao = inst;
   novo_no->esquerda = NULL;
   novo_no->direita = NULL;

   return novo_no;
}

// criação dos dados que vão estar dentro da estrutura

Instalacao* criar_instalacao(int uc, const char *nome, TipoInstalacao tipo) {
    
    Instalacao *nova = (Instalacao*) malloc(sizeof(Instalacao));
    

    if (nova == NULL) {
        printf("Erro: Falha ao alocar memoria para a instalacao.\n");
        return NULL;
    }

    // dados da instalação
    nova->uc = uc;
    strcpy(nova->nome_titular, nome);
    nova->tipo = tipo;
    nova->status = COM_ENERGIA; // toda instalação começa com energia por padrão

    return nova;
}

//inserçao
// instalacao.c (Parte 3)

NoABB* inserir_abb(NoABB *raiz, Instalacao *inst) {
    
    if (raiz == NULL) {
        return criar_no_abb(inst);
    }

    // menor, insere na esquerda
    if (inst->uc < raiz->instalacao->uc) {
        raiz->esquerda = inserir_abb(raiz->esquerda, inst);
    } 
    //  maior, insere na direita
    else if (inst->uc > raiz->instalacao->uc) {
        raiz->direita = inserir_abb(raiz->direita, inst);
    } 
    // não pode ter mais de uma uc pos instalação
    else {
        printf("Ja existe uma instalacao cadastrada com a UC %d!\n", inst->uc);
    }

   
    return raiz;
}

//busca
// instalacao.c (Parte 4)

Instalacao* buscar_abb(NoABB *raiz, int uc) {
    
    if (raiz == NULL) {
        return NULL;
    }

    if (uc == raiz->instalacao->uc) {
        return raiz->instalacao; 
    }


    if (uc < raiz->instalacao->uc) {
        return buscar_abb(raiz->esquerda, uc);
    } else {
        return buscar_abb(raiz->direita, uc);
    }
}
// lista instação sem energia

int listar_sem_energia_abb(NoABB *raiz) {
    
    if (raiz == NULL) {
        return 0;
    }

    int contador = 0;

    // em-ordem, consulta toda esquerda, raiz e depois direita

    contador += listar_sem_energia_abb(raiz->esquerda);

    
    if (raiz->instalacao->status == SEM_ENERGIA) {
        printf("UC: %d | Titular: %s | Tipo: %d\n", 
               raiz->instalacao->uc, 
               raiz->instalacao->nome_titular, 
               raiz->instalacao->tipo);
        contador++; 
    }

    // 4. Visita recursivamente a subárvore da direita
    contador += listar_sem_energia_abb(raiz->direita);

    return contador;
}


void liberar_abb(NoABB *raiz) {
    if (raiz == NULL) {
        return;
    }

    // libera primeiro as filhas
    liberar_abb(raiz->esquerda);
    liberar_abb(raiz->direita);

    
    if (raiz->instalacao != NULL) {
        free(raiz->instalacao);
    }

   
    free(raiz);
}