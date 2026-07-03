#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#define MAX 50
#define ARQUIVO_CSV "fila_impressao.csv"

typedef struct {
    int idImpressa;
    char arquivo[MAX];
    int paginas;
    char tipos;
} impressa;

typedef struct {
    impressa itens[MAX];
    int inicio;
    int fim;
} tipoNormal;

typedef struct {
    impressa itens[MAX];
    int inicio;
    int fim;
    int elementosTotal;
} tipoPrioritario;

void normal(tipoNormal * N) {
    if (N->fim == MAX) {
        printf("Está cheio o espaço!\n");
    }
    else {
        impressa nova;
        nova.tipos = 'N';

        printf("Digite seu ID de impressão: ");
        scanf("%i", &nova.idImpressa);

        getchar();

        printf("Digite seu arquivo: ");
        fgets(nova.arquivo, MAX, stdin);
        nova.arquivo[strcspn(nova.arquivo, "\n")] = '\0';

        printf("Digite suas paginas: ");
        scanf("%i", &nova.paginas);

        N->itens[N->fim] = nova;
        N->fim++;

        printf("Cadastrado com sucesso!!\n");
    }
}

void prioritario(tipoPrioritario * P) {
    if (P->elementosTotal == MAX) {
        printf("Está cheio o espaço prioritário!\n");
    }
    else {
        impressa nova;
        nova.tipos = 'P';

        printf("Digite seu ID de impressão: ");
        scanf("%i", &nova.idImpressa);

        getchar();

        printf("Digite seu arquivo: ");
        fgets(nova.arquivo, MAX, stdin);
        nova.arquivo[strcspn(nova.arquivo, "\n")] = '\0';

        printf("Digite suas paginas: ");
        scanf("%i", &nova.paginas);

        P->itens[P->fim] = nova;
        P->fim = (P->fim + 1) % MAX;
        P->elementosTotal++;

        printf("Cadastrado com sucesso!!\n");
    }
}

void listarNormal(tipoNormal * N){
    if(N->fim==0) printf("\nFila Normal vazia!\n");
    else{
        printf("\n--- TRABALHOS NA FILA NORMAL ---\n");
        for(int i=0;i<N->fim;i++)
            printf("ID: %i | Arquivo: %s | Paginas: %i | Tipo: %c\n",
            N->itens[i].idImpressa,N->itens[i].arquivo,N->itens[i].paginas,N->itens[i].tipos);
    }
}

void listarPrioritario(tipoPrioritario * P){
    if(P->elementosTotal==0) printf("\nFila Prioritaria vazia!\n");
    else{
        printf("\n--- TRABALHOS NA FILA PRIORITARIA ---\n");
        int indiceAtual=P->inicio;
        for(int i=0;i<P->elementosTotal;i++){
            printf("ID: %i | Arquivo: %s | Paginas: %i | Tipo: %c\n",
            P->itens[indiceAtual].idImpressa,P->itens[indiceAtual].arquivo,P->itens[indiceAtual].paginas,P->itens[indiceAtual].tipos);
            indiceAtual=(indiceAtual+1)%MAX;
        }
    }
}

void processarProximo(tipoPrioritario *P,tipoNormal *N){
    if(P->elementosTotal>0){
        int vez=P->inicio;
        printf("\n[IMPRIMINDO PRIORITARIO] ID: %d | Arquivo: %s | Paginas: %d\n",
        P->itens[vez].idImpressa,P->itens[vez].arquivo,P->itens[vez].paginas);
        P->inicio=(P->inicio+1)%MAX;
        P->elementosTotal--;
    }else if(N->fim>0){
        printf("\n[IMPRIMINDO NORMAL] ID: %d | Arquivo: %s | Paginas: %d\n",
        N->itens[0].idImpressa,N->itens[0].arquivo,N->itens[0].paginas);

        for(int i=0;i<N->fim-1;i++)
            N->itens[i]=N->itens[i+1];
        N->fim--;
    }else{
        printf("\nNenhum trabalho para processar em ambas as filas.\n");
    }
}

void consultarProximo(tipoNormal *N, tipoPrioritario *P){
    if(P->elementosTotal>0){
        printf("\nProximo a ser impresso (PRIORITARIO):\n");
        printf("ID: %d | Arquivo: %s | Paginas: %d\n",
        P->itens[P->inicio].idImpressa,P->itens[P->inicio].arquivo,P->itens[P->inicio].paginas);
    }else if(N->fim>0){
        printf("\nProximo a ser impresso (NORMAL):\n");
        printf("ID: %d | Arquivo: %s | Paginas: %d\n",
        N->itens[0].idImpressa,N->itens[0].arquivo,N->itens[0].paginas);
    }else{
        printf("\nNenhum trabalho na fila.\n");
    }
}

void buscarPorId(tipoNormal *N, tipoPrioritario *P){
    int id;
    printf("Digite o ID do trabalho que deseja buscar: ");
    scanf("%d", &id);

    int idx=P->inicio;
    for(int i=0;i<P->elementosTotal;i++){
        if(P->itens[idx].idImpressa==id){
            printf("\nEncontrado na fila PRIORITARIA:\n");
            printf("ID: %d | Arquivo: %s | Paginas: %d | Tipo: %c\n",
            P->itens[idx].idImpressa,P->itens[idx].arquivo,P->itens[idx].paginas,P->itens[idx].tipos);
            return;
        }
        idx=(idx+1)%MAX;
    }

    for(int i=0;i<N->fim;i++){
        if(N->itens[i].idImpressa==id){
            printf("\nEncontrado na fila NORMAL:\n");
            printf("ID: %d | Arquivo: %s | Paginas: %d | Tipo: %c\n",
            N->itens[i].idImpressa,N->itens[i].arquivo,N->itens[i].paginas,N->itens[i].tipos);
            return;
        }
    }

    printf("\nNenhum trabalho encontrado com o ID %d.\n", id);
}

int cancelarNormal(tipoNormal *N, int id){
    int pos=-1;
    for(int i=0;i<N->fim;i++){
        if(N->itens[i].idImpressa==id){
            pos=i;
            break;
        }
    }
    if(pos==-1) return 0;

    for(int i=pos;i<N->fim-1;i++)
        N->itens[i]=N->itens[i+1];
    N->fim--;
    return 1;
}

int cancelarPrioritario(tipoPrioritario *P, int id){
    int idx=P->inicio;
    int pos=-1;
    for(int i=0;i<P->elementosTotal;i++){
        if(P->itens[idx].idImpressa==id){
            pos=i;
            break;
        }
        idx=(idx+1)%MAX;
    }
    if(pos==-1) return 0;

    impressa restantes[MAX];
    int total=0;
    idx=P->inicio;
    for(int i=0;i<P->elementosTotal;i++){
        if(i!=pos){
            restantes[total]=P->itens[idx];
            total++;
        }
        idx=(idx+1)%MAX;
    }

    P->inicio=0;
    P->fim=0;
    P->elementosTotal=0;
    for(int i=0;i<total;i++){
        P->itens[P->fim]=restantes[i];
        P->fim=(P->fim+1)%MAX;
        P->elementosTotal++;
    }
    return 1;
}

void cancelarTrabalho(tipoNormal *N, tipoPrioritario *P){
    int id;
    printf("Digite o ID do trabalho que deseja cancelar: ");
    scanf("%d", &id);

    int idx=P->inicio;
    for(int i=0;i<P->elementosTotal;i++){
        if(P->itens[idx].idImpressa==id){
            printf("\nTrabalho cancelado -> Arquivo: %s | Paginas: %d | Fila: Prioritaria\n",
            P->itens[idx].arquivo, P->itens[idx].paginas);
            cancelarPrioritario(P, id);
            return;
        }
        idx=(idx+1)%MAX;
    }

    for(int i=0;i<N->fim;i++){
        if(N->itens[i].idImpressa==id){
            printf("\nTrabalho cancelado -> Arquivo: %s | Paginas: %d | Fila: Normal\n",
            N->itens[i].arquivo, N->itens[i].paginas);
            cancelarNormal(N, id);
            return;
        }
    }

    printf("\nNenhum trabalho encontrado com o ID %d.\n", id);
}

void salvarCSV(tipoNormal *N, tipoPrioritario *P, const char *nomeArquivo){
    FILE *arquivo = fopen(nomeArquivo, "w");
    if(arquivo==NULL){
        printf("Erro: não foi possível abrir '%s' para escrita.\n", nomeArquivo);
        return;
    }

    fprintf(arquivo, "id;arquivo;paginas;tipo\n");

    int idx=P->inicio;
    for(int i=0;i<P->elementosTotal;i++){
        fprintf(arquivo, "%d;%s;%d;%c\n",
        P->itens[idx].idImpressa, P->itens[idx].arquivo, P->itens[idx].paginas, P->itens[idx].tipos);
        idx=(idx+1)%MAX;
    }

    for(int i=0;i<N->fim;i++){
        fprintf(arquivo, "%d;%s;%d;%c\n",
        N->itens[i].idImpressa, N->itens[i].arquivo, N->itens[i].paginas, N->itens[i].tipos);
    }

    fclose(arquivo);
    printf("Fila salva com sucesso em '%s'.\n", nomeArquivo);
}

void carregarCSV(tipoNormal *N, tipoPrioritario *P, const char *nomeArquivo){
    FILE *arquivo = fopen(nomeArquivo, "r");
    if(arquivo==NULL){
        printf("Aviso: arquivo '%s' não encontrado. Nada foi carregado.\n", nomeArquivo);
        return;
    }

    char linha[200];
    if(fgets(linha, sizeof(linha), arquivo)==NULL){
        fclose(arquivo);
        return;
    }

    N->fim=0;
    P->inicio=0;
    P->fim=0;
    P->elementosTotal=0;

    int totalCarregados=0;
    int totalIgnorados=0;

    while(fgets(linha, sizeof(linha), arquivo)!=NULL){
        linha[strcspn(linha, "\n")]='\0';
        if(linha[0]=='\0') continue;

        char *campoId = strtok(linha, ";");
        char *campoArquivo = strtok(NULL, ";");
        char *campoPaginas = strtok(NULL, ";");
        char *campoTipo = strtok(NULL, ";");

        if(campoId==NULL || campoArquivo==NULL || campoPaginas==NULL || campoTipo==NULL){
            printf("Aviso: linha inválida ignorada -> \"%s\"\n", linha);
            totalIgnorados++;
            continue;
        }

        impressa nova;
        nova.idImpressa = atoi(campoId);
        strncpy(nova.arquivo, campoArquivo, MAX-1);
        nova.arquivo[MAX-1]='\0';
        nova.paginas = atoi(campoPaginas);
        nova.tipos = campoTipo[0];

        if(nova.tipos=='P'){
            if(P->elementosTotal<MAX){
                P->itens[P->fim]=nova;
                P->fim=(P->fim+1)%MAX;
                P->elementosTotal++;
                totalCarregados++;
            }else{
                totalIgnorados++;
            }
        }else{
            if(N->fim<MAX){
                N->itens[N->fim]=nova;
                N->fim++;
                totalCarregados++;
            }else{
                totalIgnorados++;
            }
        }
    }

    fclose(arquivo);
    printf("Carregamento concluído: %d trabalho(s) carregado(s), %d linha(s) ignorada(s).\n",
    totalCarregados, totalIgnorados);
}

int main(){
    setlocale(LC_ALL, "Portuguese");
    tipoNormal filaNormal={0};
    tipoPrioritario filaPrioritaria={0};

    int opcao;
    char opcao2, opcao3, opcao4;

    do{
        printf("\n========== SISTEMA DE IMPRESSAO ==========\n");
        printf("1 - Adicionar Trabalho Normal\n");
        printf("2 - Adicionar Trabalho Prioritario\n");
        printf("3 - Processar Proximo Trabalho\n");
        printf("4 - Listar Ambas as Filas\n");
        printf("5 - Buscar Trabalho por ID\n");
        printf("6 - Cancelar Trabalho\n");
        printf("7 - Consultar Proximo\n");
        printf("8 - Salvar Fila em CSV\n");
        printf("9 - Carregar Fila de CSV\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d",&opcao);

        switch(opcao){
            case 1:
                do{
                    system("cls");
                    normal(&filaNormal);
                    printf("Deseja cadastrar outro trabalho? (s/n)\n");
                    scanf(" %c",&opcao3);
                }while(opcao3 =='s'||opcao3 =='S');
                break;

            case 2:
                do{
                    system("cls");
                    prioritario(&filaPrioritaria);
                    printf("Deseja cadastrar outro trabalho? (s/n)\n");
                    scanf(" %c",&opcao4);
                }while(opcao4 =='s'||opcao4 =='S');
                system("cls");
                break;

            case 3:
                do{
                    processarProximo(&filaPrioritaria,&filaNormal);
                    printf("Deseja processar outro trabalho? (s/n)\n");
                    scanf(" %c",&opcao2);
                }while(opcao2 =='s'||opcao2 =='S');
                system("cls");
                break;

            case 4:
                listarNormal(&filaNormal);
                listarPrioritario(&filaPrioritaria);
                printf("Pressione ENTER para continuar.");
                getchar();
                getchar();
                system("cls");
                break;

            case 5:
                buscarPorId(&filaNormal, &filaPrioritaria);
                printf("\nPressione ENTER para continuar.");
                getchar();
                getchar();
                system("cls");
                break;

            case 6:
                cancelarTrabalho(&filaNormal, &filaPrioritaria);
                printf("\nPressione ENTER para continuar.");
                getchar();
                getchar();
                system("cls");
                break;

            case 7:
                consultarProximo(&filaNormal, &filaPrioritaria);
                printf("\nPressione ENTER para continuar.");
                getchar();
                getchar();
                system("cls");
                break;

            case 8:
                salvarCSV(&filaNormal, &filaPrioritaria, ARQUIVO_CSV);
                printf("Pressione ENTER para continuar.");
                getchar();
                getchar();
                system("cls");
                break;

            case 9:
                carregarCSV(&filaNormal, &filaPrioritaria, ARQUIVO_CSV);
                printf("Pressione ENTER para continuar.");
                getchar();
                getchar();
                system("cls");
                break;

            case 0:
                printf("Encerrando o sistema.\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    }while(opcao!=0);

    return 0;
}
