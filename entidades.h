#ifndef ENTIDADES_H
#define ENTIDADES_H

// --- ENUMS ---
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

typedef enum {
    LINHA_VIVA,
    REDE
} TipoEquipe;

typedef enum {
    DISPONIVEL,
    EM_ATENDIMENTO
} StatusEquipe;

typedef enum {
    FIO_CAIDO,
    POSTE_DANIFICADO,
    TRANSFORMADOR_DEFEITO,
    FALTA_ENERGIA
} TipoChamado;

typedef enum {
    ABERTO,
    CHAMADO_EM_ATENDIMENTO,
    CONCLUIDO,
    CANCELADO
} StatusChamado;

// --- ESTRUTURAS ---

// 1. INSTALACAO
typedef struct {
    int uc;
    char nome_titular[100];
    TipoInstalacao tipo;
    StatusInstalacao status;
} Instalacao;

// Declaracao antecipada do tipo Chamado (pra Equipe poder apontar pra ele)
typedef struct Chamado Chamado;

// 2. EQUIPE
typedef struct {
    char nome[50];
    TipoEquipe tipo;
    StatusEquipe status;
    Chamado *chamado_atual;
} Equipe;

// 3. DEFINICAO DO CHAMADO
struct Chamado {
    int id;
    int uc_instalacao;
    TipoChamado tipo;
    int urgencia;
    int ordem_chegada;
    char nome_equipe[50];
    StatusChamado status;
};

#endif