#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "entidades.h"
#include "instalacao.h"
#include "chamados.h"
#include "equipes.h"
#include "historico.h"

// limpa o buffer do teclado pra evitar bugs com scanf e fgets
static void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

// carrega as equipes padrao (Linha Viva e Rede) para Norte, Sul, Leste e Oeste
static void carregar_equipes_regiao(FilaEquipes *fila) {
    const char *regioes[4] = {"Norte", "Sul", "Leste", "Oeste"};
    char nome_eq[50];

    for (int i = 0; i < 4; i++) {
        snprintf(nome_eq, sizeof(nome_eq), "%s - Linha Viva", regioes[i]);
        Equipe *eq_lv = criar_equipe(nome_eq, LINHA_VIVA);
        if (eq_lv != NULL) {
            enfileirar_equipe(fila, eq_lv);
        }

        snprintf(nome_eq, sizeof(nome_eq), "%s - Rede", regioes[i]);
        Equipe *eq_rede = criar_equipe(nome_eq, REDE);
        if (eq_rede != NULL) {
            enfileirar_equipe(fila, eq_rede);
        }
    }
}

// exibe o menu simples do sistema
static void mostrar_menu() {
    printf("\n=== CENTRAL DE DESPACHO ELETRICO ===\n");
    printf("1. Cadastrar instalacao (\n");
    printf("2. Buscar instalacao por UC\n");
    printf("3. Listar instalacoes sem energia\n");
    printf("4. Abrir chamado \n");
    printf("5. Listar chamados abertos\n");
    printf("6. Adicionar equipe EMERGENCIAL \n");
    printf("7. Listar equipes disponiveis\n");
    printf("8. Despachar proximo chamado\n");
    printf("9. Encerrar chamado de uma equipe\n");
    printf("10. Navegar historico (atual / avancar / voltar)\n");
    printf("0. Sair e liberar memoria\n");
    printf("Escolha: ");
}

int main() {
    // inicializa as estruturas dos 4 modulos
    NoABB *raiz_abb = NULL;
    FilaPrioridade *fila_chamados = criar_fila_prioridade(10);
    FilaEquipes *fila_equipes = criar_fila_equipes();
    ListaHistorico *historico = criar_historico();

    // carrega as 8 equipes regionais padrao na fila FIFO
    carregar_equipes_regiao(fila_equipes);

    // guarda equipes que estao em atendimento pra poder encerrar o chamado depois
    int cap_ativas = 10;
    int qtd_ativas = 0;
    Equipe **equipes_ativas = (Equipe**) malloc(sizeof(Equipe*) * cap_ativas);

    int opcao;

    do {
        mostrar_menu();
        if (scanf("%d", &opcao) != 1) {
            limpar_buffer();
            printf("Entrada invalida!\n");
            continue;
        }
        limpar_buffer();

        if (opcao == 1) {
            int uc, tipo_int;
            char nome[100];

            printf("UC: ");
            scanf("%d", &uc);
            limpar_buffer();

            printf("Titular: ");
            fgets(nome, sizeof(nome), stdin);
            nome[strcspn(nome, "\n")] = '\0'; // tira o \n do final

            printf("Tipo (0-Residencial, 1-Comercial, 2-Industrial, 3-Servico Essencial): ");
            scanf("%d", &tipo_int);
            limpar_buffer();

            Instalacao *inst = criar_instalacao(uc, nome, (TipoInstalacao)tipo_int);
            if (inst != NULL) {
                raiz_abb = inserir_abb(raiz_abb, inst);
            }

        } else if (opcao == 2) {
            int uc;
            printf("Buscar UC: ");
            scanf("%d", &uc);
            limpar_buffer();

            Instalacao *achada = buscar_abb(raiz_abb, uc);
            if (achada != NULL) {
                printf("Encontrada -> UC: %d | Titular: %s | Tipo: %d | Status: %s\n",
                       achada->uc, achada->nome_titular, achada->tipo,
                       achada->status == COM_ENERGIA ? "COM_ENERGIA" : "SEM_ENERGIA");
            } else {
                printf("UC %d nao encontrada.\n", uc);
            }

        } else if (opcao == 3) {
            int total_sem = listar_sem_energia_abb(raiz_abb);
            printf("Total sem energia: %d\n", total_sem);

        } else if (opcao == 4) {
            int uc, tipo_int;
            printf("UC do chamado: ");
            scanf("%d", &uc);
            limpar_buffer();

            Instalacao *inst = buscar_abb(raiz_abb, uc);
            if (inst == NULL) {
                printf("Cadastre a instalacao antes de abrir chamado!\n");
                continue;
            }

            printf("Tipo (0-Fio caido, 1-Poste danificado, 2-Transformador, 3-Falta de energia): ");
            scanf("%d", &tipo_int);
            limpar_buffer();

            Chamado *novo = criar_chamado(fila_chamados, inst, (TipoChamado)tipo_int);
            if (novo != NULL) {
                if (!inserir_chamado(fila_chamados, novo)) {
                    free(novo); // evita leak se nao entrou na fila (ex: duplicado)
                    inst->status = COM_ENERGIA;
                } else {
                    printf("Chamado #%d aberto (urgencia %d).\n", novo->id, novo->urgencia);
                }
            }

        } else if (opcao == 5) {
            listar_chamados_abertos(fila_chamados);

        } else if (opcao == 6) {
            char nome[50];
            int tipo_int;

            // novas inclusoes pelo menu sao de cunho emergencial (reforco extra)
            printf("=== CADASTRO DE EQUIPE EMERGENCIAL ===\n");
            printf("Aviso: As equipes padrao (Linha Viva e Rede para Norte, Sul, Leste e Oeste) ja estao na fila.\n");
            printf("Use esta opcao apenas para reforco EMERGENCIAL.\n");
            printf("Nome da equipe emergencial: ");
            fgets(nome, sizeof(nome), stdin);
            nome[strcspn(nome, "\n")] = '\0';

            printf("Tipo (0-Linha Viva, 1-Rede): ");
            scanf("%d", &tipo_int);
            limpar_buffer();

            Equipe *eq = criar_equipe(nome, (TipoEquipe)tipo_int);
            if (eq != NULL) {
                enfileirar_equipe(fila_equipes, eq);
                printf("Equipe emergencial %s adicionada ao fim da fila FIFO.\n", eq->nome);
            }

        } else if (opcao == 7) {
            listar_equipes_disponiveis(fila_equipes);

        } else if (opcao == 8) {
            if (fila_chamados->tamanho == 0) {
                printf("Nao ha chamados na fila.\n");
                continue;
            }
            if (fila_equipes->inicio == NULL) {
                printf("Nao ha equipes disponiveis.\n");
                continue;
            }

            // pega a equipe da frente (FIFO) e o chamado mais urgente (Min-Heap)
            Equipe *eq = desenfileirar_equipe(fila_equipes);
            Chamado *ch = remover_proximo_chamado(fila_chamados);

            // vincula a equipe ao chamado e atualiza os estados
            eq->status = EM_ATENDIMENTO;
            eq->chamado_atual = ch;
            ch->status = CHAMADO_EM_ATENDIMENTO;
            strcpy(ch->nome_equipe, eq->nome);

            if (qtd_ativas == cap_ativas) {
                cap_ativas *= 2;
                equipes_ativas = (Equipe**) realloc(equipes_ativas, sizeof(Equipe*) * cap_ativas);
            }
            equipes_ativas[qtd_ativas++] = eq;

            printf("Despachado: %s -> Chamado #%d (UC %d, urgencia %d)\n",
                   eq->nome, ch->id, ch->uc_instalacao, ch->urgencia);

        } else if (opcao == 9) {
            if (qtd_ativas == 0) {
                printf("Nenhuma equipe em atendimento no momento.\n");
                continue;
            }

            printf("Equipes em atendimento:\n");
            for (int i = 0; i < qtd_ativas; i++) {
                printf("%d) %s (Chamado #%d, UC %d)\n",
                       i, equipes_ativas[i]->nome,
                       equipes_ativas[i]->chamado_atual->id,
                       equipes_ativas[i]->chamado_atual->uc_instalacao);
            }

            int idx, status_op;
            printf("Escolha o indice da equipe: ");
            scanf("%d", &idx);
            limpar_buffer();

            if (idx < 0 || idx >= qtd_ativas) {
                printf("Indice invalido!\n");
                continue;
            }

            printf("Encerrar como (1-CONCLUIDO, 2-CANCELADO): ");
            scanf("%d", &status_op);
            limpar_buffer();

            Equipe *eq = equipes_ativas[idx];
            Instalacao *inst = buscar_abb(raiz_abb, eq->chamado_atual->uc_instalacao);
            StatusChamado st = (status_op == 1) ? CONCLUIDO : CANCELADO;

            if (encerrar_chamado(historico, eq, inst, st)) {
                // equipe volta pro fim da fila FIFO disponivel
                enfileirar_equipe(fila_equipes, eq);

                // remove da lista de equipes ativas
                for (int i = idx; i < qtd_ativas - 1; i++) {
                    equipes_ativas[i] = equipes_ativas[i + 1];
                }
                qtd_ativas--;
            }

        } else if (opcao == 10) {
            char cmd;
            exibir_no_historico(historico->atual);
            printf("[a] avancar | [v] voltar | [l] listar tudo | [s] sair da navegacao: ");
            scanf(" %c", &cmd);
            limpar_buffer();

            if (cmd == 'a') {
                exibir_no_historico(avancar_historico(historico));
            } else if (cmd == 'v') {
                exibir_no_historico(voltar_historico(historico));
            } else if (cmd == 'l') {
                listar_historico_completo(historico);
            }
        }

    } while (opcao != 0);

    // libera equipes que ainda estavam em atendimento ao sair
    for (int i = 0; i < qtd_ativas; i++) {
        free(equipes_ativas[i]->chamado_atual);
        free(equipes_ativas[i]);
    }
    free(equipes_ativas);


    liberar_fila_prioridade(fila_chamados);
    liberar_fila_equipes(fila_equipes);
    liberar_historico(historico);
    liberar_abb(raiz_abb);

    printf("Memoria liberada. Encerrando...\n");
    return 0;
}