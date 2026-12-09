/*
 * ==========================================================================
 *  SmartObra - Controle de Atividades de Obra
 *  Disciplina: Laboratorio de Programacao - UFMA
 *  Atividade P3
 * --------------------------------------------------------------------------
 *  O programa ajuda a planejar e acompanhar uma obra: cadastra atividades
 *  (servicos), mostra o cronograma em forma de grafico de Gantt, compara o
 *  avanco planejado com o realizado (Curva S) e guarda tudo em arquivo.
 *
 *  Conceitos da disciplina usados:
 *   - variaveis, tipos de dados, operadores, entrada e saida
 *   - condicionais (if / else if / else e switch case)
 *   - lacos de repeticao (for, while, do-while)
 *   - vetores (lista de atividades, curva S, contadores de status)
 *   - strings (nomes, busca por trecho do nome, conversao p/ minusculas)
 *   - matrizes (grade do grafico de Gantt: atividades x dias)
 *   - structs (Atividade e Obra)
 *   - ponteiros e funcoes (passagem por referencia, retorno por ponteiro)
 *   - arquivos (salvar/carregar dados e exportar relatorio .txt)
 * ==========================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ATIV   30          /* quantidade maxima de atividades      */
#define MAX_DIAS   30          /* horizonte do cronograma, em dias     */
#define TAM_NOME   50
#define TAM_RESP   30
#define ARQ_DADOS  "obra.txt"       /* arquivo com os dados salvos     */
#define ARQ_RELAT  "relatorio.txt"  /* relatorio exportado             */

/* ----------------------------- STRUCTS ---------------------------------- */

typedef struct {
    int   id;
    char  nome[TAM_NOME];
    char  responsavel[TAM_RESP];
    int   inicio;      /* dia de inicio (1 .. MAX_DIAS)  */
    int   duracao;     /* duracao em dias                */
    float avanco;      /* percentual realizado (0 a 100) */
} Atividade;

typedef struct {
    char      nomeObra[TAM_NOME];
    int       diaAtual;           /* dia da obra usado nas comparacoes */
    int       qtd;                /* atividades cadastradas            */
    int       proximoId;
    Atividade lista[MAX_ATIV];    /* vetor de structs                  */
} Obra;

/* Status possiveis de uma atividade (usados como indice de vetor) */
enum { CONCLUIDA, ADIANTADA, NO_PRAZO, ATRASADA, NAO_INICIADA, QTD_STATUS };

const char *NOMES_STATUS[QTD_STATUS] = {
    "CONCLUIDA", "ADIANTADA", "NO PRAZO", "ATRASADA", "NAO INICIADA"
};

/* ------------------------ PROTOTIPOS DAS FUNCOES ------------------------ */

/* entrada de dados */
void  lerTexto(const char *msg, char *destino, int tamanho);
int   lerInteiro(const char *msg, int min, int max);
float lerReal(const char *msg, float min, float max);
void  pausar(void);

/* strings */
void  paraMinusculo(const char *origem, char *destino);

/* operacoes com atividades */
int   buscarIndicePorId(const Obra *obra, int id);
void  cadastrarAtividade(Obra *obra);
void  listarAtividades(const Obra *obra);
void  buscarPorNome(const Obra *obra);
void  atualizarAvanco(Obra *obra);
void  removerAtividade(Obra *obra);
void  alterarDiaAtual(Obra *obra);

/* calculos */
float planejadoAtividade(const Atividade *a, int dia);
int   statusAtividade(const Atividade *a, int dia);
void  calcularAvancoObra(const Obra *obra, int dia, float *planejado, float *realizado);

/* visualizacao */
void  montarGantt(const Obra *obra, char gantt[MAX_ATIV][MAX_DIAS]);
void  exibirGantt(const Obra *obra);
void  exibirCurvaS(const Obra *obra);
void  exibirRelatorio(const Obra *obra, FILE *saida);

/* arquivos */
int   salvarObra(const Obra *obra, const char *arquivo);
int   carregarObra(Obra *obra, const char *arquivo);
void  exportarRelatorio(const Obra *obra);

/* menu */
void  exibirMenu(const Obra *obra);

/* ============================== MAIN ==================================== */

int main(void) {
    Obra obra;
    int opcao;

    /* tenta carregar uma obra salva; se nao existir, cria uma nova */
    if (carregarObra(&obra, ARQ_DADOS)) {
        printf("\nDados carregados de \"%s\" (%d atividades).\n", ARQ_DADOS, obra.qtd);
    } else {
        printf("\n=== SmartObra - nova obra ===\n");
        lerTexto("Nome da obra: ", obra.nomeObra, TAM_NOME);
        obra.diaAtual  = 1;
        obra.qtd       = 0;
        obra.proximoId = 1;
    }

    do {
        exibirMenu(&obra);
        opcao = lerInteiro("Escolha uma opcao: ", 0, 10);

        switch (opcao) {
            case 1:  cadastrarAtividade(&obra);  break;
            case 2:  listarAtividades(&obra);    break;
            case 3:  buscarPorNome(&obra);       break;
            case 4:  atualizarAvanco(&obra);     break;
            case 5:  removerAtividade(&obra);    break;
            case 6:  exibirGantt(&obra);         break;
            case 7:  exibirCurvaS(&obra);        break;
            case 8:  exibirRelatorio(&obra, stdout); break;
            case 9:  alterarDiaAtual(&obra);     break;
            case 10: exportarRelatorio(&obra);   break;
            case 0:
                if (salvarObra(&obra, ARQ_DADOS))
                    printf("\nDados salvos em \"%s\". Ate logo!\n", ARQ_DADOS);
                else
                    printf("\nErro ao salvar os dados!\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }

        if (opcao != 0) {
            salvarObra(&obra, ARQ_DADOS);   /* salvamento automatico */
            pausar();
        }
    } while (opcao != 0);

    return 0;
}

/* ========================= ENTRADA DE DADOS ============================= */

/* Le uma linha de texto com fgets e remove o '\n' do final */
void lerTexto(const char *msg, char *destino, int tamanho) {
    int i;
    do {
        printf("%s", msg);
        if (fgets(destino, tamanho, stdin) == NULL) {
            destino[0] = '\0';
            exit(0);                     /* fim da entrada */
        }
        destino[strcspn(destino, "\n")] = '\0';

        /* ';' e usado como separador no arquivo, entao trocamos por ',' */
        for (i = 0; destino[i] != '\0'; i++) {
            if (destino[i] == ';') destino[i] = ',';
        }
    } while (strlen(destino) == 0);
}

/* Le um inteiro entre min e max, repetindo ate o usuario acertar */
int lerInteiro(const char *msg, int min, int max) {
    char linha[64];
    int valor, ok;
    do {
        printf("%s", msg);
        if (fgets(linha, sizeof(linha), stdin) == NULL) exit(0);
        ok = sscanf(linha, "%d", &valor) == 1 && valor >= min && valor <= max;
        if (!ok) printf("  Valor invalido! Digite um numero de %d a %d.\n", min, max);
    } while (!ok);
    return valor;
}

/* Le um numero real entre min e max (aceita virgula ou ponto) */
float lerReal(const char *msg, float min, float max) {
    char linha[64];
    float valor;
    int i, ok;
    do {
        printf("%s", msg);
        if (fgets(linha, sizeof(linha), stdin) == NULL) exit(0);
        for (i = 0; linha[i] != '\0'; i++) {
            if (linha[i] == ',') linha[i] = '.';
        }
        ok = sscanf(linha, "%f", &valor) == 1 && valor >= min && valor <= max;
        if (!ok) printf("  Valor invalido! Digite um numero de %.0f a %.0f.\n", min, max);
    } while (!ok);
    return valor;
}

void pausar(void) {
    char lixo[8];
    printf("\nPressione ENTER para continuar...");
    if (fgets(lixo, sizeof(lixo), stdin) == NULL) exit(0);
}

/* ============================== STRINGS ================================= */

/* Copia a string 'origem' para 'destino' em letras minusculas */
void paraMinusculo(const char *origem, char *destino) {
    int i = 0;
    while (origem[i] != '\0') {
        destino[i] = (char) tolower((unsigned char) origem[i]);
        i++;
    }
    destino[i] = '\0';
}

/* ======================= OPERACOES COM ATIVIDADES ======================= */

/* Retorna a posicao da atividade no vetor, ou -1 se nao encontrar */
int buscarIndicePorId(const Obra *obra, int id) {
    int i;
    for (i = 0; i < obra->qtd; i++) {
        if (obra->lista[i].id == id) return i;
    }
    return -1;
}

void cadastrarAtividade(Obra *obra) {
    Atividade *nova;     /* ponteiro para a proxima posicao livre do vetor */

    if (obra->qtd >= MAX_ATIV) {
        printf("\nLimite de %d atividades atingido.\n", MAX_ATIV);
        return;
    }

    nova = &obra->lista[obra->qtd];

    printf("\n--- Cadastrar atividade ---\n");
    lerTexto("Nome da atividade: ", nova->nome, TAM_NOME);
    lerTexto("Responsavel: ", nova->responsavel, TAM_RESP);
    nova->inicio  = lerInteiro("Dia de inicio (1 a 30): ", 1, MAX_DIAS);
    nova->duracao = lerInteiro("Duracao em dias: ", 1, MAX_DIAS - nova->inicio + 1);
    nova->avanco  = 0.0f;
    nova->id      = obra->proximoId;

    obra->proximoId++;
    obra->qtd++;

    printf("\nAtividade cadastrada com ID %d (dias %d a %d).\n",
           nova->id, nova->inicio, nova->inicio + nova->duracao - 1);
}

void listarAtividades(const Obra *obra) {
    int i;
    const Atividade *a;

    printf("\n--- Atividades da obra: %s ---\n", obra->nomeObra);
    if (obra->qtd == 0) {
        printf("Nenhuma atividade cadastrada.\n");
        return;
    }

    printf("%-3s %-28s %-15s %6s %5s %7s  %s\n",
           "ID", "Atividade", "Responsavel", "Inicio", "Dur.", "Avanco", "Status");
    for (i = 0; i < obra->qtd; i++) {
        a = &obra->lista[i];
        printf("%-3d %-28.28s %-15.15s %6d %5d %6.1f%%  %s\n",
               a->id, a->nome, a->responsavel, a->inicio, a->duracao, a->avanco,
               NOMES_STATUS[statusAtividade(a, obra->diaAtual)]);
    }
}

/* Busca atividades que contenham um trecho do nome (sem diferenciar
   maiusculas e minusculas) */
void buscarPorNome(const Obra *obra) {
    char termo[TAM_NOME], termoMin[TAM_NOME], nomeMin[TAM_NOME];
    int i, encontrados = 0;

    printf("\n--- Buscar atividade ---\n");
    lerTexto("Digite parte do nome: ", termo, TAM_NOME);
    paraMinusculo(termo, termoMin);

    for (i = 0; i < obra->qtd; i++) {
        paraMinusculo(obra->lista[i].nome, nomeMin);
        if (strstr(nomeMin, termoMin) != NULL) {
            printf("  [ID %d] %s - %s - %.1f%%\n",
                   obra->lista[i].id, obra->lista[i].nome,
                   obra->lista[i].responsavel, obra->lista[i].avanco);
            encontrados++;
        }
    }

    if (encontrados == 0)
        printf("Nenhuma atividade encontrada com \"%s\".\n", termo);
    else
        printf("%d atividade(s) encontrada(s).\n", encontrados);
}

void atualizarAvanco(Obra *obra) {
    int id, pos;
    Atividade *a;

    if (obra->qtd == 0) {
        printf("\nNenhuma atividade cadastrada.\n");
        return;
    }

    listarAtividades(obra);
    id  = lerInteiro("\nID da atividade: ", 1, obra->proximoId);
    pos = buscarIndicePorId(obra, id);

    if (pos == -1) {
        printf("Atividade nao encontrada.\n");
        return;
    }

    a = &obra->lista[pos];
    printf("Atividade: %s (avanco atual: %.1f%%)\n", a->nome, a->avanco);
    a->avanco = lerReal("Novo percentual realizado (0 a 100): ", 0, 100);
    printf("Avanco atualizado! Status: %s\n",
           NOMES_STATUS[statusAtividade(a, obra->diaAtual)]);
}

void removerAtividade(Obra *obra) {
    int id, pos, i;
    char resp[8];

    if (obra->qtd == 0) {
        printf("\nNenhuma atividade cadastrada.\n");
        return;
    }

    listarAtividades(obra);
    id  = lerInteiro("\nID da atividade a remover: ", 1, obra->proximoId);
    pos = buscarIndicePorId(obra, id);

    if (pos == -1) {
        printf("Atividade nao encontrada.\n");
        return;
    }

    printf("Remover \"%s\"? (s/n): ", obra->lista[pos].nome);
    if (fgets(resp, sizeof(resp), stdin) == NULL) exit(0);

    if (resp[0] == 's' || resp[0] == 'S') {
        /* desloca as atividades seguintes uma posicao para tras */
        for (i = pos; i < obra->qtd - 1; i++) {
            obra->lista[i] = obra->lista[i + 1];
        }
        obra->qtd--;
        printf("Atividade removida.\n");
    } else {
        printf("Remocao cancelada.\n");
    }
}

void alterarDiaAtual(Obra *obra) {
    printf("\nDia atual da obra: %d\n", obra->diaAtual);
    obra->diaAtual = lerInteiro("Novo dia atual (1 a 30): ", 1, MAX_DIAS);
    printf("Dia atual alterado para %d.\n", obra->diaAtual);
}

/* ============================== CALCULOS ================================ */

/* Percentual que a atividade DEVERIA ter ate o fim do 'dia' informado */
float planejadoAtividade(const Atividade *a, int dia) {
    int fim = a->inicio + a->duracao - 1;

    if (dia < a->inicio)
        return 0.0f;
    else if (dia >= fim)
        return 100.0f;
    else
        return (float)(dia - a->inicio + 1) / a->duracao * 100.0f;
}

/* Compara o planejado com o realizado e devolve o status */
int statusAtividade(const Atividade *a, int dia) {
    float plan = planejadoAtividade(a, dia);

    if (a->avanco >= 100.0f)                 return CONCLUIDA;
    if (plan == 0.0f && a->avanco == 0.0f)   return NAO_INICIADA;
    if (a->avanco < plan - 0.5f)             return ATRASADA;
    if (a->avanco > plan + 0.5f)             return ADIANTADA;
    return NO_PRAZO;
}

/* Calcula o avanco geral da obra, ponderado pela duracao de cada
   atividade. Os resultados voltam pelos ponteiros 'planejado' e
   'realizado' (passagem por referencia). */
void calcularAvancoObra(const Obra *obra, int dia, float *planejado, float *realizado) {
    int i, pesoTotal = 0;
    float somaPlan = 0.0f, somaReal = 0.0f;

    for (i = 0; i < obra->qtd; i++) {
        pesoTotal += obra->lista[i].duracao;
        somaPlan  += planejadoAtividade(&obra->lista[i], dia) * obra->lista[i].duracao;
        somaReal  += obra->lista[i].avanco * obra->lista[i].duracao;
    }

    if (pesoTotal > 0) {
        *planejado = somaPlan / pesoTotal;
        *realizado = somaReal / pesoTotal;
    } else {
        *planejado = 0.0f;
        *realizado = 0.0f;
    }
}

/* =========================== VISUALIZACAO =============================== */

/* Preenche a MATRIZ do Gantt:
     '#' = parte ja executada
     '-' = parte planejada que falta executar
     '.' = dia sem trabalho nessa atividade */
void montarGantt(const Obra *obra, char gantt[MAX_ATIV][MAX_DIAS]) {
    int i, d, diasFeitos;
    const Atividade *a;

    for (i = 0; i < obra->qtd; i++) {
        a = &obra->lista[i];
        diasFeitos = (int)(a->avanco / 100.0f * a->duracao + 0.5f);

        for (d = 0; d < MAX_DIAS; d++) {
            int dia = d + 1;
            if (dia < a->inicio || dia > a->inicio + a->duracao - 1)
                gantt[i][d] = '.';
            else if (dia < a->inicio + diasFeitos)
                gantt[i][d] = '#';
            else
                gantt[i][d] = '-';
        }
    }
}

void exibirGantt(const Obra *obra) {
    char gantt[MAX_ATIV][MAX_DIAS];
    int i, d;

    printf("\n--- Cronograma (Gantt) - %s ---\n", obra->nomeObra);
    if (obra->qtd == 0) {
        printf("Nenhuma atividade cadastrada.\n");
        return;
    }

    montarGantt(obra, gantt);

    /* cabecalho com as dezenas e as unidades dos dias */
    printf("%-22s ", "Dia ->");
    for (d = 1; d <= MAX_DIAS; d++) printf("%c", d >= 10 ? '0' + d / 10 : ' ');
    printf("\n%-22s ", "");
    for (d = 1; d <= MAX_DIAS; d++) printf("%d", d % 10);
    printf("\n");

    for (i = 0; i < obra->qtd; i++) {
        printf("%2d %-19.19s ", obra->lista[i].id, obra->lista[i].nome);
        for (d = 0; d < MAX_DIAS; d++) printf("%c", gantt[i][d]);
        printf(" %5.1f%%\n", obra->lista[i].avanco);
    }

    /* seta indicando o dia atual */
    printf("%-22s ", "");
    for (d = 1; d < obra->diaAtual; d++) printf(" ");
    printf("^ hoje (dia %d)\n", obra->diaAtual);
    printf("\nLegenda: # executado   - a executar   . sem atividade\n");
}

/* Curva S: avanco planejado acumulado dia a dia (VETOR), com o
   realizado marcado no dia atual */
void exibirCurvaS(const Obra *obra) {
    float curva[MAX_DIAS];
    float plan, real;
    int d, b, barras, ultimoDia = 1;

    printf("\n--- Curva S - %s ---\n", obra->nomeObra);
    if (obra->qtd == 0) {
        printf("Nenhuma atividade cadastrada.\n");
        return;
    }

    /* preenche o vetor com o planejado de cada dia */
    for (d = 0; d < MAX_DIAS; d++) {
        calcularAvancoObra(obra, d + 1, &curva[d], &real);
        if (curva[d] < 100.0f) ultimoDia = d + 2;  /* ultimo dia com trabalho */
    }
    if (ultimoDia > MAX_DIAS) ultimoDia = MAX_DIAS;

    printf("Dia  Planejado  0%%       50%%      100%%\n");
    for (d = 0; d < ultimoDia; d++) {
        barras = (int)(curva[d] / 5.0f + 0.5f);   /* 1 barra = 5% */
        printf("%3d  %7.1f%%  ", d + 1, curva[d]);
        for (b = 0; b < barras; b++) printf("=");
        if (d + 1 == obra->diaAtual) printf("  <- hoje");
        printf("\n");
    }

    calcularAvancoObra(obra, obra->diaAtual, &plan, &real);
    printf("\nNo dia %d: planejado %.1f%% | realizado %.1f%% | desvio %+.1f pontos\n",
           obra->diaAtual, plan, real, real - plan);

    if (real >= plan - 0.5f)
        printf("Situacao: obra em dia ou adiantada.\n");
    else
        printf("Situacao: obra ATRASADA em relacao ao planejado.\n");
}

/* Relatorio geral. Recebe um FILE* para poder escrever tanto na tela
   (stdout) quanto em um arquivo texto. */
void exibirRelatorio(const Obra *obra, FILE *saida) {
    int contagem[QTD_STATUS] = {0};   /* vetor de contadores por status */
    int i, s;
    float plan, real;
    const Atividade *a;

    fprintf(saida, "\n========== RELATORIO DA OBRA ==========\n");
    fprintf(saida, "Obra: %s\n", obra->nomeObra);
    fprintf(saida, "Dia atual: %d\n", obra->diaAtual);
    fprintf(saida, "Atividades cadastradas: %d\n\n", obra->qtd);

    if (obra->qtd == 0) {
        fprintf(saida, "Nenhuma atividade cadastrada.\n");
        return;
    }

    for (i = 0; i < obra->qtd; i++) {
        a = &obra->lista[i];
        s = statusAtividade(a, obra->diaAtual);
        contagem[s]++;
        fprintf(saida, "[%2d] %-28.28s plan. %5.1f%% | real. %5.1f%% | %s\n",
                a->id, a->nome, planejadoAtividade(a, obra->diaAtual),
                a->avanco, NOMES_STATUS[s]);
    }

    fprintf(saida, "\nResumo por status:\n");
    for (s = 0; s < QTD_STATUS; s++) {
        fprintf(saida, "  %-13s %d\n", NOMES_STATUS[s], contagem[s]);
    }

    calcularAvancoObra(obra, obra->diaAtual, &plan, &real);
    fprintf(saida, "\nAvanco fisico geral: planejado %.1f%% | realizado %.1f%%\n", plan, real);

    if (contagem[ATRASADA] > 0) {
        fprintf(saida, "Atencao: %d atividade(s) atrasada(s):\n", contagem[ATRASADA]);
        for (i = 0; i < obra->qtd; i++) {
            if (statusAtividade(&obra->lista[i], obra->diaAtual) == ATRASADA)
                fprintf(saida, "  - %s (resp.: %s)\n",
                        obra->lista[i].nome, obra->lista[i].responsavel);
        }
    }
    fprintf(saida, "=======================================\n");
}

/* ============================== ARQUIVOS ================================ */

/* Formato do arquivo:
     linha 1: nome da obra
     linha 2: diaAtual;qtd;proximoId
     demais : id;nome;responsavel;inicio;duracao;avanco            */
int salvarObra(const Obra *obra, const char *arquivo) {
    FILE *fp = fopen(arquivo, "w");
    int i;

    if (fp == NULL) return 0;

    fprintf(fp, "%s\n", obra->nomeObra);
    fprintf(fp, "%d;%d;%d\n", obra->diaAtual, obra->qtd, obra->proximoId);
    for (i = 0; i < obra->qtd; i++) {
        fprintf(fp, "%d;%s;%s;%d;%d;%.1f\n",
                obra->lista[i].id, obra->lista[i].nome, obra->lista[i].responsavel,
                obra->lista[i].inicio, obra->lista[i].duracao, obra->lista[i].avanco);
    }

    fclose(fp);
    return 1;
}

int carregarObra(Obra *obra, const char *arquivo) {
    FILE *fp = fopen(arquivo, "r");
    int i, qtdArquivo;
    Atividade *a;

    if (fp == NULL) return 0;    /* arquivo ainda nao existe */

    if (fgets(obra->nomeObra, TAM_NOME, fp) == NULL) {
        fclose(fp);
        return 0;
    }
    obra->nomeObra[strcspn(obra->nomeObra, "\n")] = '\0';

    if (fscanf(fp, "%d;%d;%d\n", &obra->diaAtual, &qtdArquivo, &obra->proximoId) != 3) {
        fclose(fp);
        return 0;
    }

    obra->qtd = 0;
    for (i = 0; i < qtdArquivo && i < MAX_ATIV; i++) {
        a = &obra->lista[i];
        if (fscanf(fp, "%d;%49[^;];%29[^;];%d;%d;%f\n",
                   &a->id, a->nome, a->responsavel,
                   &a->inicio, &a->duracao, &a->avanco) == 6) {
            obra->qtd++;
        }
    }

    fclose(fp);
    return 1;
}

void exportarRelatorio(const Obra *obra) {
    FILE *fp = fopen(ARQ_RELAT, "w");

    if (fp == NULL) {
        printf("\nErro ao criar o arquivo de relatorio.\n");
        return;
    }

    exibirRelatorio(obra, fp);   /* mesma funcao, saida no arquivo */
    fclose(fp);
    printf("\nRelatorio exportado para \"%s\".\n", ARQ_RELAT);
}

/* ================================ MENU ================================== */

void exibirMenu(const Obra *obra) {
    float plan, real;
    calcularAvancoObra(obra, obra->diaAtual, &plan, &real);

    printf("\n==============================================\n");
    printf("  SmartObra - %s\n", obra->nomeObra);
    printf("  Dia %d | Planejado %.1f%% | Realizado %.1f%%\n", obra->diaAtual, plan, real);
    printf("==============================================\n");
    printf("  1 - Cadastrar atividade\n");
    printf("  2 - Listar atividades\n");
    printf("  3 - Buscar atividade por nome\n");
    printf("  4 - Atualizar avanco de atividade\n");
    printf("  5 - Remover atividade\n");
    printf("  6 - Ver cronograma (Gantt)\n");
    printf("  7 - Ver Curva S\n");
    printf("  8 - Ver relatorio geral\n");
    printf("  9 - Alterar dia atual da obra\n");
    printf(" 10 - Exportar relatorio (.txt)\n");
    printf("  0 - Salvar e sair\n");
    printf("----------------------------------------------\n");
}
