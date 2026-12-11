# SmartObra

Programa em C, de terminal, para acompanhar o andamento de uma obra: cadastra as atividades, compara o **planejado** com o **realizado** dia a dia e aponta quais atividades estão atrasadas e quem é o responsável por cada uma.

Projeto da **P3 de Laboratório de Programação (UFMA)**, dezembro de 2026.

📺 **Vídeo de apresentação:** [assista no YouTube](https://youtu.be/B8YVrpXNy1k)

![Cronograma em Gantt no terminal](docs/gantt.png)

## O problema

Em uma obra, o atraso quase nunca aparece de uma vez. Ele se acumula aos poucos, em atividades que ninguém acompanhou de perto. Para responder se a obra está no prazo, é preciso comparar o que estava planejado até hoje com o que foi realmente executado. O SmartObra faz essa comparação.

## Funcionalidades

| Opção | Função |
| --- | --- |
| 1 | Cadastrar atividade (nome, responsável, dia de início, duração) |
| 2 | Listar atividades com avanço e status |
| 3 | Buscar atividade por parte do nome (sem diferenciar maiúsculas) |
| 4 | Atualizar o avanço realizado (%) |
| 5 | Remover atividade |
| 6 | Ver o cronograma em gráfico de Gantt |
| 7 | Ver a Curva S (avanço planejado dia a dia) |
| 8 | Ver o relatório geral |
| 9 | Alterar o dia atual da obra |
| 10 | Exportar o relatório para `relatorio.txt` |
| 0 | Salvar e sair |

Os dados são salvos automaticamente em `obra.txt` a cada operação e carregados quando o programa abre.

### Status das atividades

| Status | Quando aparece |
| --- | --- |
| CONCLUIDA | Avanço realizado em 100% |
| ADIANTADA | Realizado acima do planejado para o dia |
| NO PRAZO | Realizado igual ao planejado |
| ATRASADA | Realizado abaixo do planejado |
| NAO INICIADA | Ainda não começou e não deveria ter começado |

## Como funciona o cálculo

- **Planejado de uma atividade no dia atual:** 0% antes do início, 100% depois do fim e, no meio, proporcional aos dias que já passaram (`dias passados ÷ duração`).
- **Avanço da obra inteira:** média ponderada pela duração. Uma atividade de 6 dias pesa o dobro de uma de 3 dias.
- **Cronograma:** montado como uma matriz de atividades × dias (até 30 atividades e 30 dias).

![Curva S no terminal](docs/curva-s.png)

## Como compilar e executar

Com o GCC (Linux, macOS ou Windows com MinGW/Dev-C++):

```bash
gcc -Wall -std=c99 smartobra.c -o smartobra
./smartobra          # no Windows: smartobra.exe
```

Na primeira execução, o programa pede o nome da obra. Nas próximas, ele carrega o `obra.txt` da mesma pasta.

### Testar com a obra de exemplo

A pasta [`exemplos`](exemplos) tem a obra usada no vídeo:

| Arquivo | Conteúdo |
| --- | --- |
| `obra_inicio.txt` | Reforma de galpão com 3 atividades, no dia 1, sem avanço |
| `obra_dia8.txt` | A mesma obra no dia 8, com 4 atividades e o avanço atualizado |
| `relatorio.txt` | Relatório exportado pela opção 10 no dia 8 |

Para usar, copie um dos arquivos `obra_*.txt` para a pasta do programa com o nome `obra.txt`:

```bash
cp exemplos/obra_dia8.txt obra.txt
./smartobra
```

### Formato do `obra.txt`

```
Reforma do Galpao Industrial          <- nome da obra
8;4;5                                 <- dia atual; quantidade de atividades; próximo ID
1;Mobilizacao do canteiro;Ana;1;3;100.0   <- id; nome; responsável; início; duração; avanço
```

## Conceitos de C aplicados

| Conceito | Onde aparece |
| --- | --- |
| Variáveis, tipos e entrada/saída | `int`, `float`, `char[]`, `printf`, `fgets` + `sscanf` com validação |
| Condicionais (`if`/`else if`/`switch`) | Cálculo do planejado, status das atividades, menu |
| Laços (`for`, `while`, `do-while`) | Menu principal, listagens, buscas |
| Vetores | Lista de atividades, vetor da Curva S, contadores por status |
| Strings | Busca com `strstr`, conversão para minúsculas, `strcspn` |
| Matrizes | Grade do Gantt `char gantt[MAX_ATIV][MAX_DIAS]` |
| Structs | `Atividade` e `Obra` |
| Ponteiros e funções | Passagem por referência (`Obra *`) e retorno de dois valores por ponteiro |
| Arquivos | `fopen`, `fprintf`, `fscanf`; o relatório usa a mesma função para tela e arquivo |

![Menu do programa](docs/menu.png)

## Equipe

- Alexsandro
- Fábio Rogério
- Gabriel
- Geovanne Saraiva ([@SpaceGeovanne](https://github.com/SpaceGeovanne))
- Inácio
