// instalacao.h
#ifndef INSTALACAO_H
#define INSTALACAO_H

// estrutura da ABB

typedef struct NoABB {
    Instalacao *instalacao;     // Ponteiro para a instalação alocada
    struct NoABB *esquerda;
    struct NoABB *direita;
} NoABB;

// enum para deixa o código mais fácil por atribuir um numero ao nome, evita erro

typedef enum {
    RESIDENCIAL,
    COMERCIAL,
    INDUSTRIAL,
    SERVICO_ESSENCIAL
} TipoInstalacao;

typedef enum {
    COM_ENERGIA,
    SEM_ENERGIA
} StatusInstalacao;

typedef struct {
    int uc;                     
    char nome_titular[100];
    TipoInstalacao tipo;
    StatusInstalacao status;
} Instalacao;

// ABB 



#endif