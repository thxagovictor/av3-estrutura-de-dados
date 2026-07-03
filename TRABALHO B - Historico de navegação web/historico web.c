#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define MAX 100
#define ARQUIVO_CSV "historico.csv"

typedef struct {
    char url[100];
    char titulo[50];
    char dataHora[20];
} PaginaWeb;

typedef struct {
    PaginaWeb dados[MAX];
    int topo;
} Pilha;

void lerLinha(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) != NULL) {
        size_t len = strlen(destino);
        if (len > 0 && destino[len - 1] == '\n') {
            destino[len - 1] = '\0';
        } else if (len > 0) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }
    } else {
        destino[0] = '\0';
    }
}

int lerInteiro(void) {
    char buffer[64];
    lerLinha(buffer, sizeof(buffer));
    return atoi(buffer);
}

void pausar(void) {
    printf("\nPressione ENTER para voltar ao menu principal...");
    getchar();
}

int push(Pilha *p, PaginaWeb pagina) {
    if (p->topo == MAX - 1) {
        printf("Erro: pilha cheia! Não foi possível empilhar \"%s\".\n", pagina.url);
        return 0;
    }
    p->topo++;
    p->dados[p->topo] = pagina;
    return 1;
}

int pop(Pilha *p, PaginaWeb *saida) {
    if (p->topo == -1) {
        return 0;
    }
    *saida = p->dados[p->topo];
    p->topo--;
    return 1;
}

int peek(Pilha *p, PaginaWeb *saida) {
    if (p->topo == -1) {
        return 0;
    }
    *saida = p->dados[p->topo];
    return 1;
}

void listar(Pilha *p, const char *nomePilha) {
    if (p->topo == -1) {
        printf("Pilha \"%s\" vazia.\n", nomePilha);
        return;
    }
    printf("\n-- %s --\n", nomePilha);
    for (int i = p->topo; i >= 0; i--) {
        printf("%d) %s | %s | %s\n",
               p->topo - i + 1, p->dados[i].url, p->dados[i].titulo, p->dados[i].dataHora);
    }
}

void salvarCSV(Pilha *historico, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "w");
    if (arquivo == NULL) {
        printf("Erro: não foi possível abrir '%s' para escrita.\n", nomeArquivo);
        return;
    }

    fprintf(arquivo, "url;titulo;dataHora\n");

    for (int i = 0; i <= historico->topo; i++) {
        fprintf(arquivo, "%s;%s;%s\n",
                historico->dados[i].url,
                historico->dados[i].titulo,
                historico->dados[i].dataHora);
    }

    fclose(arquivo);
    printf("Histórico salvo com sucesso em '%s'.\n", nomeArquivo);
}

void carregarCSV(Pilha *historico, Pilha *futuro, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL) {
        printf("Aviso: arquivo '%s' não encontrado. Nada foi carregado.\n", nomeArquivo);
        return;
    }

    char linha[256];

    if (fgets(linha, sizeof(linha), arquivo) == NULL) {
        fclose(arquivo);
        return;
    }

    historico->topo = -1;
    futuro->topo = -1;

    int totalCarregados = 0;
    int totalIgnorados = 0;

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        size_t len = strlen(linha);
        if (len > 0 && linha[len - 1] == '\n') linha[len - 1] = '\0';
        if (linha[0] == '\0') continue;

        char *campoUrl      = strtok(linha, ";");
        char *campoTitulo   = strtok(NULL, ";");
        char *campoDataHora = strtok(NULL, ";");

        if (campoUrl == NULL || campoTitulo == NULL || campoDataHora == NULL) {
            printf("Aviso: linha inválida ignorada -> \"%s\"\n", linha);
            totalIgnorados++;
            continue;
        }

        PaginaWeb pagina;
        strncpy(pagina.url, campoUrl, sizeof(pagina.url) - 1);
        pagina.url[sizeof(pagina.url) - 1] = '\0';
        strncpy(pagina.titulo, campoTitulo, sizeof(pagina.titulo) - 1);
        pagina.titulo[sizeof(pagina.titulo) - 1] = '\0';
        strncpy(pagina.dataHora, campoDataHora, sizeof(pagina.dataHora) - 1);
        pagina.dataHora[sizeof(pagina.dataHora) - 1] = '\0';

        if (push(historico, pagina)) {
            totalCarregados++;
        } else {
            totalIgnorados++;
        }
    }

    fclose(arquivo);
    printf("Carregamento concluído: %d página(s) carregada(s), %d linha(s) ignorada(s).\n",
           totalCarregados, totalIgnorados);
}

void limparTela(void) {
 system("cls");
}

void exibirMenu(void) {
    printf("\n--- Histórico de Navegação Web ---\n");
    printf("1 - Visitar página nova\n");
    printf("2 - Voltar\n");
    printf("3 - Avançar\n");
    printf("4 - Consultar página atual\n");
    printf("5 - Listar histórico\n");
    printf("6 - Listar páginas disponíveis para avançar\n");
    printf("7 - Salvar histórico em CSV\n");
    printf("8 - Carregar histórico de CSV\n");
    printf("0 - Sair\n");
    printf("Escolha uma opção: ");
}

int main(void) {
    setlocale(LC_ALL, "Portuguese");

    Pilha historico, futuro;
    historico.topo = -1;
    futuro.topo = -1;

    int opcao;

    do {
        limparTela();
        exibirMenu();
        opcao = lerInteiro();

        switch (opcao) {
            case 1: {
                PaginaWeb pagina;

                printf("URL: ");
                lerLinha(pagina.url, sizeof(pagina.url));

                printf("Título da página: ");
                lerLinha(pagina.titulo, sizeof(pagina.titulo));

                printf("Data/hora (ex: 02/07/2026 14:30): ");
                lerLinha(pagina.dataHora, sizeof(pagina.dataHora));

                if (push(&historico, pagina)) {
                    futuro.topo = -1;
                    printf("Página \"%s\" visitada e adicionada ao histórico.\n", pagina.url);
                }
                pausar();
                break;
            }

            case 2: {
                if (historico.topo <= 0) {
                    printf("Não tem página anterior pra voltar.\n");
                } else {
                    PaginaWeb pagina, atual;
                    pop(&historico, &pagina);
                    push(&futuro, pagina);
                    printf("Voltou de \"%s\".\n", pagina.url);
                    peek(&historico, &atual);
                    printf("Página atual: \"%s\"\n", atual.url);
                }
                pausar();
                break;
            }

            case 3: {
                if (futuro.topo == -1) {
                    printf("Erro: não há página para avançar.\n");
                } else {
                    PaginaWeb pagina;
                    pop(&futuro, &pagina);
                    push(&historico, pagina);
                    printf("Avançou para \"%s\".\n", pagina.url);
                }
                pausar();
                break;
            }

            case 4: {
                PaginaWeb atual;
                if (peek(&historico, &atual)) {
                    printf("\n--- Página atual ---\n");
                    printf("URL.....: %s\n", atual.url);
                    printf("Título..: %s\n", atual.titulo);
                    printf("Data/hora: %s\n", atual.dataHora);
                    printf("---------------------\n");
                } else {
                    printf("Erro: nenhuma página no histórico.\n");
                }
                pausar();
                break;
            }

            case 5:
                listar(&historico, "HISTORICO");
                pausar();
                break;

            case 6:
                listar(&futuro, "Páginas disponíveis para avançar");
                pausar();
                break;

            case 7:
                salvarCSV(&historico, ARQUIVO_CSV);
                pausar();
                break;

            case 8:
                carregarCSV(&historico, &futuro, ARQUIVO_CSV);
                pausar();
                break;

            case 0:
                printf("Encerrando o programa...\n");
                break;

            default:
                printf("Opção inválida! Tente novamente.\n");
                pausar();
        }

    } while (opcao != 0);

    return 0;
}
