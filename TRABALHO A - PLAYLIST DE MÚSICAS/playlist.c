#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define MAX 100
#define TAM_TITULO 50
#define TAM_ARTISTA 50
#define TAM_GENERO 30
#define TAM_LINHA 300
#define NOME_ARQUIVO "musicas.csv"

#define COR_RESET    "\033[0m"
#define COR_TITULO   "\033[1;36m"
#define COR_SUCESSO  "\033[1;32m"
#define COR_ERRO     "\033[1;31m"
#define COR_AVISO    "\033[1;33m"

typedef struct {
    int id;
    char titulo[TAM_TITULO];
    char artista[TAM_ARTISTA];
    int duracao;
    char genero[TAM_GENERO];
} Musica;

#define ORDENAR_ID       1
#define ORDENAR_TITULO   2
#define ORDENAR_ARTISTA  3
#define ORDENAR_DURACAO  4

void limparTela(void);
void pausar(void);
void abrirTela(const char *titulo);
void removerQuebraLinha(char *texto);
int lerInteiro(const char *mensagem, int minimo, int maximo);
void lerTexto(const char *mensagem, char *destino, int tamanho);
int confirmar(const char *mensagem);
void exibirMenu(void);
void imprimirMusicaDetalhada(Musica m);

int existeId(Musica lista[], int quantidade, int id);
int buscarIndicePorId(Musica lista[], int quantidade, int id);

void inserirMusica(Musica lista[], int *quantidade, int *alterado);
void listarMusicas(Musica lista[], int quantidade);
void buscarMusica(Musica lista[], int quantidade);
void editarMusica(Musica lista[], int quantidade, int *alterado);
void excluirMusica(Musica lista[], int *quantidade, int *alterado);
void salvarCSV(Musica lista[], int quantidade, int *alterado);
void carregarCSV(Musica lista[], int *quantidade);

void buscarParcial(Musica lista[], int quantidade);
void exibirEstatisticas(Musica lista[], int quantidade);
void menuOrdenar(Musica lista[], int quantidade, int *alterado);
void ordenarPorCampo(Musica lista[], int quantidade, int campo);
void textoMinusculo(const char *origem, char *destino);

int main(void) {
    setlocale(LC_ALL, "Portuguese");
    Musica lista[MAX];
    int quantidade = 0;
    int alterado = 0;
    int opcao;

    carregarCSV(lista, &quantidade);
    pausar();

    do {
        limparTela();
        exibirMenu();
        opcao = lerInteiro("Escolha uma opção: ", 0, 9);

        switch (opcao) {
            case 1:
                abrirTela("INSERIR MÚSICA");
                inserirMusica(lista, &quantidade, &alterado);
                pausar();
                break;
            case 2:
                abrirTela("BUSCAR MÚSICA POR ID");
                buscarMusica(lista, quantidade);
                pausar();
                break;
            case 3:
                abrirTela("EDITAR MÚSICA");
                editarMusica(lista, quantidade, &alterado);
                pausar();
                break;
            case 4:
                abrirTela("EXCLUIR MÚSICA");
                excluirMusica(lista, &quantidade, &alterado);
                pausar();
                break;
            case 5:
                abrirTela("LISTAGEM DA PLAYLIST");
                listarMusicas(lista, quantidade);
                pausar();
                break;
            case 6:
                abrirTela("SALVAR EM ARQUIVO CSV");
                salvarCSV(lista, quantidade, &alterado);
                pausar();
                break;
            case 7:
                abrirTela("BUSCA PARCIAL (TÍTULO OU ARTISTA)");
                buscarParcial(lista, quantidade);
                pausar();
                break;
            case 8:
                abrirTela("ESTATÍSTICAS DA PLAYLIST");
                exibirEstatisticas(lista, quantidade);
                pausar();
                break;
            case 9:
                abrirTela("ORDENAR PLAYLIST");
                menuOrdenar(lista, quantidade, &alterado);
                pausar();
                break;
            case 0:
                if (alterado && confirmar("Existem alterações não salvas. Deseja salvar antes de sair")) {
                    salvarCSV(lista, quantidade, &alterado);
                }
                printf("\n%sEncerrando o programa. Até mais!%s\n", COR_SUCESSO, COR_RESET);
                break;
        }
    } while (opcao != 0);

    return 0;
}

void limparTela(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pausar(void) {
    printf("\nPressione ENTER para continuar...");
    getchar();
}

void removerQuebraLinha(char *texto) {
    int tamanho = (int) strlen(texto);
    if (tamanho > 0 && texto[tamanho - 1] == '\n') {
        texto[tamanho - 1] = '\0';
    }
}

int lerInteiro(const char *mensagem, int minimo, int maximo) {
    char linha[TAM_LINHA];
    int valor = minimo;
    int valido;

    do {
        printf("%s", mensagem);
        valido = 0;

        if (fgets(linha, sizeof(linha), stdin) == NULL) {
            printf("\n%sEntrada encerrada inesperadamente.%s\n", COR_ERRO, COR_RESET);
            exit(1);
        }
        removerQuebraLinha(linha);

        if (sscanf(linha, "%d", &valor) == 1) {
            if (valor >= minimo && valor <= maximo) {
                valido = 1;
            } else {
                printf("%sValor fora do intervalo permitido (%d a %d).%s\n",
                       COR_ERRO, minimo, maximo, COR_RESET);
            }
        } else {
            printf("%sEntrada inválida. Digite um número inteiro.%s\n", COR_ERRO, COR_RESET);
        }
    } while (!valido);

    return valor;
}

void lerTexto(const char *mensagem, char *destino, int tamanho) {
    int valido = 0;

    do {
        printf("%s", mensagem);

        if (fgets(destino, tamanho, stdin) == NULL) {
            printf("\n%sEntrada encerrada inesperadamente.%s\n", COR_ERRO, COR_RESET);
            exit(1);
        }
        removerQuebraLinha(destino);

        if (strlen(destino) == 0) {
            printf("%sO campo não pode ficar vazio.%s\n", COR_ERRO, COR_RESET);
        } else if (strchr(destino, ';') != NULL) {
            printf("%sO texto não pode conter o caractere ';'.%s\n", COR_ERRO, COR_RESET);
        } else {
            valido = 1;
        }
    } while (!valido);
}

int confirmar(const char *mensagem) {
    char resposta[TAM_LINHA];

    printf("%s (S/N)? ", mensagem);
    if (fgets(resposta, sizeof(resposta), stdin) == NULL) {
        return 0;
    }
    removerQuebraLinha(resposta);

    return (resposta[0] == 'S' || resposta[0] == 's');
}

void abrirTela(const char *titulo) {
    limparTela();
    printf("%s==============================================%s\n", COR_TITULO, COR_RESET);
    printf("%s  %s%s\n", COR_TITULO, titulo, COR_RESET);
    printf("%s==============================================%s\n\n", COR_TITULO, COR_RESET);
}

void exibirMenu(void) {
    printf("%s==============================================%s\n", COR_TITULO, COR_RESET);
    printf("%s  PLAYLIST DE MÚSICAS - MENU PRINCIPAL%s\n", COR_TITULO, COR_RESET);
    printf("%s==============================================%s\n\n", COR_TITULO, COR_RESET);
    printf("  1 - Inserir música\n");
    printf("  2 - Buscar música por ID\n");
    printf("  3 - Editar música\n");
    printf("  4 - Excluir música\n");
    printf("  5 - Listar todas as músicas\n");
    printf("  6 - Salvar em arquivo CSV\n");
    printf("  7 - Busca parcial por título ou artista\n");
    printf("  8 - Ver estatísticas da playlist\n");
    printf("  9 - Ordenar playlist\n");
    printf("  0 - Sair\n");
    printf("%s----------------------------------------------%s\n", COR_TITULO, COR_RESET);
}

void imprimirMusicaDetalhada(Musica m) {
    int minutos = m.duracao / 60;
    int segundos = m.duracao % 60;

    printf("ID.......: %d\n", m.id);
    printf("Título...: %s\n", m.titulo);
    printf("Artista..: %s\n", m.artista);
    printf("Duração..: %d segundos (%d:%02d)\n", m.duracao, minutos, segundos);
    printf("Gênero...: %s\n", m.genero);
}

int existeId(Musica lista[], int quantidade, int id) {
    return buscarIndicePorId(lista, quantidade, id) != -1;
}

int buscarIndicePorId(Musica lista[], int quantidade, int id) {
    int i;

    for (i = 0; i < quantidade; i++) {
        if (lista[i].id == id) {
            return i;
        }
    }
    return -1;
}

void inserirMusica(Musica lista[], int *quantidade, int *alterado) {
    Musica nova;

    if (*quantidade >= MAX) {
        printf("%sNão é possível inserir: a playlist está cheia (%d músicas).%s\n",
               COR_ERRO, MAX, COR_RESET);
        return;
    }

    nova.id = lerInteiro("ID da música: ", 1, 999999);

    if (existeId(lista, *quantidade, nova.id)) {
        printf("%sJá existe uma música cadastrada com o ID %d.%s\n", COR_ERRO, nova.id, COR_RESET);
        return;
    }

    lerTexto("Título: ", nova.titulo, TAM_TITULO);
    lerTexto("Artista: ", nova.artista, TAM_ARTISTA);
    nova.duracao = lerInteiro("Duração em segundos: ", 1, 36000);
    lerTexto("Gênero: ", nova.genero, TAM_GENERO);

    lista[*quantidade] = nova;
    (*quantidade)++;
    *alterado = 1;

    printf("\n%sMúsica cadastrada com sucesso!%s\n", COR_SUCESSO, COR_RESET);
}

void listarMusicas(Musica lista[], int quantidade) {
    int i;

    if (quantidade == 0) {
        printf("%sA playlist está vazia.%s\n", COR_AVISO, COR_RESET);
        return;
    }

    printf("%-6s %-25s %-20s %-10s %-15s\n", "ID", "TÍTULO", "ARTISTA", "DURAÇÃO", "GÊNERO");
    printf("---------------------------------------------------------------------------\n");

    for (i = 0; i < quantidade; i++) {
        char duracaoFormatada[16];
        sprintf(duracaoFormatada, "%d:%02d", lista[i].duracao / 60, lista[i].duracao % 60);

        printf("%-6d %-25s %-20s %-10s %-15s\n",
               lista[i].id, lista[i].titulo, lista[i].artista,
               duracaoFormatada, lista[i].genero);
    }

    printf("---------------------------------------------------------------------------\n");
    printf("Total: %d música(s)\n", quantidade);
}

void buscarMusica(Musica lista[], int quantidade) {
    int id, indice;

    if (quantidade == 0) {
        printf("%sA playlist está vazia.%s\n", COR_AVISO, COR_RESET);
        return;
    }

    id = lerInteiro("Digite o ID da música que deseja buscar: ", 1, 999999);
    indice = buscarIndicePorId(lista, quantidade, id);

    if (indice == -1) {
        printf("%sNenhuma música encontrada com o ID %d.%s\n", COR_ERRO, id, COR_RESET);
        return;
    }

    printf("\n%sMúsica encontrada:%s\n\n", COR_SUCESSO, COR_RESET);
    imprimirMusicaDetalhada(lista[indice]);
}

void editarMusica(Musica lista[], int quantidade, int *alterado) {
    int id, indice;

    if (quantidade == 0) {
        printf("%sA playlist está vazia. Nada para editar.%s\n", COR_AVISO, COR_RESET);
        return;
    }

    id = lerInteiro("Digite o ID da música que deseja editar: ", 1, 999999);
    indice = buscarIndicePorId(lista, quantidade, id);

    if (indice == -1) {
        printf("%sNenhuma música encontrada com o ID %d.%s\n", COR_ERRO, id, COR_RESET);
        return;
    }

    printf("\nDados atuais:\n");
    imprimirMusicaDetalhada(lista[indice]);

    printf("\nDigite os novos dados (o ID não pode ser alterado):\n");
    lerTexto("Novo título: ", lista[indice].titulo, TAM_TITULO);
    lerTexto("Novo artista: ", lista[indice].artista, TAM_ARTISTA);
    lista[indice].duracao = lerInteiro("Nova duração em segundos: ", 1, 36000);
    lerTexto("Novo gênero: ", lista[indice].genero, TAM_GENERO);

    *alterado = 1;
    printf("\n%sMúsica atualizada com sucesso!%s\n", COR_SUCESSO, COR_RESET);
}

void excluirMusica(Musica lista[], int *quantidade, int *alterado) {
    int id, indice, i;

    if (*quantidade == 0) {
        printf("%sA playlist está vazia. Nada para excluir.%s\n", COR_AVISO, COR_RESET);
        return;
    }

    id = lerInteiro("Digite o ID da música que deseja excluir: ", 1, 999999);
    indice = buscarIndicePorId(lista, *quantidade, id);

    if (indice == -1) {
        printf("%sNenhuma música encontrada com o ID %d.%s\n", COR_ERRO, id, COR_RESET);
        return;
    }

    printf("\nMúsica que será excluída:\n");
    imprimirMusicaDetalhada(lista[indice]);

    if (!confirmar("\nTem certeza que deseja excluir esta música")) {
        printf("\n%sExclusão cancelada.%s\n", COR_AVISO, COR_RESET);
        return;
    }

    for (i = indice; i < *quantidade - 1; i++) {
        lista[i] = lista[i + 1];
    }

    (*quantidade)--;
    *alterado = 1;

    printf("\n%sMúsica excluída com sucesso!%s\n", COR_SUCESSO, COR_RESET);
}

void salvarCSV(Musica lista[], int quantidade, int *alterado) {
    FILE *arquivo;
    int i;

    arquivo = fopen(NOME_ARQUIVO, "w");
    if (arquivo == NULL) {
        printf("%sErro ao abrir o arquivo '%s' para escrita.%s\n", COR_ERRO, NOME_ARQUIVO, COR_RESET);
        return;
    }

    fprintf(arquivo, "id;titulo;artista;duracao;genero\n");
    for (i = 0; i < quantidade; i++) {
        fprintf(arquivo, "%d;%s;%s;%d;%s\n",
                lista[i].id, lista[i].titulo, lista[i].artista, lista[i].duracao, lista[i].genero);
    }

    fclose(arquivo);
    *alterado = 0;

    printf("%s%d música(s) salva(s) com sucesso em '%s'.%s\n",
           COR_SUCESSO, quantidade, NOME_ARQUIVO, COR_RESET);
}

void carregarCSV(Musica lista[], int *quantidade) {
    FILE *arquivo;
    char linha[TAM_LINHA];
    int primeiraLinha = 1;
    int linhasInvalidas = 0;

    arquivo = fopen(NOME_ARQUIVO, "r");
    if (arquivo == NULL) {
        printf("%sArquivo '%s' não encontrado. Uma nova playlist será criada.%s\n",
               COR_AVISO, NOME_ARQUIVO, COR_RESET);
        return;
    }

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        char *campoId, *campoTitulo, *campoArtista, *campoDuracao, *campoGenero;
        Musica m;

        removerQuebraLinha(linha);

        if (primeiraLinha) {
            primeiraLinha = 0;
            continue;
        }
        if (strlen(linha) == 0) {
            continue;
        }
        if (*quantidade >= MAX) {
            printf("%sO arquivo tem mais registros do que o limite (%d). Os demais foram ignorados.%s\n",
                   COR_AVISO, MAX, COR_RESET);
            break;
        }

        campoId = strtok(linha, ";");
        campoTitulo = strtok(NULL, ";");
        campoArtista = strtok(NULL, ";");
        campoDuracao = strtok(NULL, ";");
        campoGenero = strtok(NULL, ";");

        if (campoId == NULL || campoTitulo == NULL || campoArtista == NULL ||
            campoDuracao == NULL || campoGenero == NULL) {
            linhasInvalidas++;
            continue;
        }

        m.id = atoi(campoId);
        strncpy(m.titulo, campoTitulo, TAM_TITULO - 1);
        m.titulo[TAM_TITULO - 1] = '\0';
        strncpy(m.artista, campoArtista, TAM_ARTISTA - 1);
        m.artista[TAM_ARTISTA - 1] = '\0';
        m.duracao = atoi(campoDuracao);
        strncpy(m.genero, campoGenero, TAM_GENERO - 1);
        m.genero[TAM_GENERO - 1] = '\0';

        if (existeId(lista, *quantidade, m.id)) {
            linhasInvalidas++;
            continue;
        }

        lista[*quantidade] = m;
        (*quantidade)++;
    }

    fclose(arquivo);

    printf("%s%d música(s) carregada(s) de '%s'.%s\n",
           COR_SUCESSO, *quantidade, NOME_ARQUIVO, COR_RESET);

    if (linhasInvalidas > 0) {
        printf("%s%d linha(s) inválida(s) ou duplicada(s) foram ignoradas.%s\n",
               COR_AVISO, linhasInvalidas, COR_RESET);
    }
}

void textoMinusculo(const char *origem, char *destino) {
    int i;

    for (i = 0; origem[i] != '\0'; i++) {
        destino[i] = (char) tolower((unsigned char) origem[i]);
    }
    destino[i] = '\0';
}

void buscarParcial(Musica lista[], int quantidade) {
    char termo[TAM_TITULO];
    char termoMinusculo[TAM_TITULO];
    char tituloMinusculo[TAM_TITULO];
    char artistaMinusculo[TAM_ARTISTA];
    int i;
    int encontrados = 0;

    if (quantidade == 0) {
        printf("%sA playlist está vazia.%s\n", COR_AVISO, COR_RESET);
        return;
    }

    lerTexto("Digite parte do título ou do artista: ", termo, TAM_TITULO);
    textoMinusculo(termo, termoMinusculo);

    printf("\nResultados encontrados:\n\n");

    for (i = 0; i < quantidade; i++) {
        textoMinusculo(lista[i].titulo, tituloMinusculo);
        textoMinusculo(lista[i].artista, artistaMinusculo);

        if (strstr(tituloMinusculo, termoMinusculo) != NULL ||
            strstr(artistaMinusculo, termoMinusculo) != NULL) {
            imprimirMusicaDetalhada(lista[i]);
            printf("---------------------------------------------\n");
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("%sNenhuma música encontrada para o termo \"%s\".%s\n", COR_AVISO, termo, COR_RESET);
    } else {
        printf("Total encontrado: %d música(s)\n", encontrados);
    }
}

void exibirEstatisticas(Musica lista[], int quantidade) {
    int i;
    int duracaoTotal = 0;
    int indiceMaisLonga = 0;
    int indiceMaisCurta = 0;
    double duracaoMedia;

    if (quantidade == 0) {
        printf("%sA playlist está vazia. Não há estatísticas para mostrar.%s\n", COR_AVISO, COR_RESET);
        return;
    }

    for (i = 0; i < quantidade; i++) {
        duracaoTotal += lista[i].duracao;

        if (lista[i].duracao > lista[indiceMaisLonga].duracao) {
            indiceMaisLonga = i;
        }
        if (lista[i].duracao < lista[indiceMaisCurta].duracao) {
            indiceMaisCurta = i;
        }
    }
    duracaoMedia = (double) duracaoTotal / quantidade;

    printf("Total de músicas cadastradas: %d\n", quantidade);
    printf("Duração total da playlist...: %d segundos (%d min %d s)\n",
           duracaoTotal, duracaoTotal / 60, duracaoTotal % 60);
    printf("Duração média por música....: %.1f segundos\n", duracaoMedia);

    printf("\nMúsica mais longa:\n");
    imprimirMusicaDetalhada(lista[indiceMaisLonga]);

    printf("\nMúsica mais curta:\n");
    imprimirMusicaDetalhada(lista[indiceMaisCurta]);
}

void ordenarPorCampo(Musica lista[], int quantidade, int campo) {
    int i, j, indiceMenor;
    Musica auxiliar;

    for (i = 0; i < quantidade - 1; i++) {
        indiceMenor = i;

        for (j = i + 1; j < quantidade; j++) {
            int trocar = 0;

            switch (campo) {
                case ORDENAR_ID:
                    trocar = lista[j].id < lista[indiceMenor].id;
                    break;
                case ORDENAR_TITULO:
                    trocar = strcmp(lista[j].titulo, lista[indiceMenor].titulo) < 0;
                    break;
                case ORDENAR_ARTISTA:
                    trocar = strcmp(lista[j].artista, lista[indiceMenor].artista) < 0;
                    break;
                case ORDENAR_DURACAO:
                    trocar = lista[j].duracao < lista[indiceMenor].duracao;
                    break;
            }

            if (trocar) {
                indiceMenor = j;
            }
        }

        if (indiceMenor != i) {
            auxiliar = lista[i];
            lista[i] = lista[indiceMenor];
            lista[indiceMenor] = auxiliar;
        }
    }
}

void menuOrdenar(Musica lista[], int quantidade, int *alterado) {
    int opcao;

    if (quantidade == 0) {
        printf("%sA playlist está vazia. Não há o que ordenar.%s\n", COR_AVISO, COR_RESET);
        return;
    }

    printf("Ordenar playlist por:\n");
    printf("  1 - ID\n");
    printf("  2 - Título\n");
    printf("  3 - Artista\n");
    printf("  4 - Duração\n");
    printf("  0 - Cancelar\n\n");

    opcao = lerInteiro("Escolha uma opção: ", 0, 4);
    if (opcao == 0) {
        printf("\nOperação cancelada.\n");
        return;
    }

    ordenarPorCampo(lista, quantidade, opcao);
    *alterado = 1;

    printf("\n%sPlaylist ordenada com sucesso!%s\n\n", COR_SUCESSO, COR_RESET);
    listarMusicas(lista, quantidade);
}