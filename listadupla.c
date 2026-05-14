#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    int dado;
    struct No *ant;
    struct No *prox;
} No;

typedef struct {
    No  *cabeca;   
    int  tamanho;
} Lista;


Lista *criar_lista(void)
{
    Lista *L = (Lista *)malloc(sizeof(Lista));
    if (!L) { perror("malloc"); exit(EXIT_FAILURE); }

    L->cabeca = (No *)malloc(sizeof(No));
    if (!L->cabeca) { perror("malloc"); exit(EXIT_FAILURE); }

    L->cabeca->dado = 0;
    L->cabeca->prox = L->cabeca;
    L->cabeca->ant  = L->cabeca;
    L->tamanho = 0;
    return L;
}

void destruir_lista(Lista *L)
{
    No *atual = L->cabeca->prox;
    while (atual != L->cabeca) {
        No *tmp = atual->prox;
        free(atual);
        atual = tmp;
    }
    free(L->cabeca);
    free(L);
}

static void inserir_entre(No *anterior, No *posterior, int dado)
{
    No *novo = (No *)malloc(sizeof(No));
    if (!novo) { perror("malloc"); exit(EXIT_FAILURE); }

    novo->dado  = dado;
    novo->prox  = posterior;
    novo->ant   = anterior;
    anterior->prox = novo;
    posterior->ant = novo;
}

/* Create */

void inserir_inicio(Lista *L, int dado)
{
    inserir_entre(L->cabeca, L->cabeca->prox, dado);
    L->tamanho++;
}

void inserir_fim(Lista *L, int dado)
{
    inserir_entre(L->cabeca->ant, L->cabeca, dado);
    L->tamanho++;
}

int inserir_posicao(Lista *L, int posicao, int dado)
{
    if (posicao < 0 || posicao > L->tamanho) {
        printf("[ERRO] Posicao %d invalida (tamanho atual: %d).\n",
               posicao, L->tamanho);
        return 0;
    }

    No *atual = L->cabeca;
    for (int i = 0; i < posicao; i++)
        atual = atual->prox;

    inserir_entre(atual, atual->prox, dado);
    L->tamanho++;
    return 1;
}

/*Read*/

void exibir(const Lista *L)
{
    if (L->tamanho == 0) {
        printf("[INFO] Lista vazia.\n");
        return;
    }

    printf("sentinela <-> ");
    No *atual = L->cabeca->prox;
    while (atual != L->cabeca) {
        printf("%d", atual->dado);
        if (atual->prox != L->cabeca)
            printf(" <-> ");
        atual = atual->prox;
    }
    printf(" <-> sentinela  (tamanho: %d)\n", L->tamanho);
}

void exibir_reverso(const Lista *L)
{
    if (L->tamanho == 0) {
        printf("[INFO] Lista vazia.\n");
        return;
    }

    printf("sentinela <-> ");
    No *atual = L->cabeca->ant;
    while (atual != L->cabeca) {
        printf("%d", atual->dado);
        if (atual->ant != L->cabeca)
            printf(" <-> ");
        atual = atual->ant;
    }
    printf(" <-> sentinela  (reverso)\n");
}

No *buscar(const Lista *L, int dado)
{
    No *atual = L->cabeca->prox;
    while (atual != L->cabeca) {
        if (atual->dado == dado)
            return atual;
        atual = atual->prox;
    }
    return NULL;
}

No *obter_posicao(const Lista *L, int posicao)
{
    if (posicao < 0 || posicao >= L->tamanho)
        return NULL;

    No *atual = L->cabeca->prox;
    for (int i = 0; i < posicao; i++)
        atual = atual->prox;
    return atual;
}

/*Update*/

int atualizar_valor(Lista *L, int antigo, int novo)
{
    No *no = buscar(L, antigo);
    if (!no) {
        printf("[ERRO] Valor %d nao encontrado.\n", antigo);
        return 0;
    }
    no->dado = novo;
    printf("[OK] %d -> %d atualizado.\n", antigo, novo);
    return 1;
}

int atualizar_posicao(Lista *L, int posicao, int novo_dado)
{
    No *no = obter_posicao(L, posicao);
    if (!no) {
        printf("[ERRO] Posicao %d invalida.\n", posicao);
        return 0;
    }
    printf("[OK] posicao %d: %d -> %d atualizado.\n",
           posicao, no->dado, novo_dado);
    no->dado = novo_dado;
    return 1;
}

/* Delete */
  

static void remover_no(Lista *L, No *no)
{
    no->ant->prox = no->prox;
    no->prox->ant = no->ant;
    free(no);
    L->tamanho--;
}

int remover_valor(Lista *L, int dado)
{
    No *no = buscar(L, dado);
    if (!no) {
        printf("[ERRO] Valor %d nao encontrado.\n", dado);
        return 0;
    }
    remover_no(L, no);
    printf("[OK] Valor %d removido.\n", dado);
    return 1;
}

int remover_posicao(Lista *L, int posicao)
{
    No *no = obter_posicao(L, posicao);
    if (!no) {
        printf("[ERRO] Posicao %d invalida.\n", posicao);
        return 0;
    }
    printf("[OK] Posicao %d (valor %d) removida.\n", posicao, no->dado);
    remover_no(L, no);
    return 1;
}

int remover_inicio(Lista *L)
{
    if (L->tamanho == 0) {
        printf("[ERRO] Lista vazia.\n");
        return 0;
    }
    return remover_posicao(L, 0);
}

int remover_fim(Lista *L)
{
    if (L->tamanho == 0) {
        printf("[ERRO] Lista vazia.\n");
        return 0;
    }
    return remover_posicao(L, L->tamanho - 1);
}

/*menu*/

static void menu(void)
{
    printf("LISTA CIRCULAR DUPLAMENTE ENCADEADA\n");
    printf("1. Inserir no inicio\n");
    printf("2. Inserir no fim\n");
    printf("3. Inserir em posicao\n");
    printf("4. Exibir (frente)\n");
    printf("5. Exibir (reverso)\n");
    printf("6. Buscar valor\n");
    printf("7. Atualizar por valor\n");
    printf("8. Atualizar por posicao\n");
    printf("9. Remover por valor\n");
    printf("10. Remover por posicao\n");
    printf("11. Remover inicio\n");
    printf("12. Remover fim \n");
    printf("0. Sair\n");
    printf("Opcao: ");
}

int main(void)
{
    Lista *L = criar_lista();
    int opcao, dado, dado2, pos;

    do {
        menu();
        if (scanf("%d", &opcao) != 1) break;

        switch (opcao) {
        case 1:
            printf("Valor: "); scanf("%d", &dado);
            inserir_inicio(L, dado);
            printf("[OK] %d inserido no inicio.\n", dado);
            break;

        case 2:
            printf("Valor: "); scanf("%d", &dado);
            inserir_fim(L, dado);
            printf("[OK] %d inserido no fim.\n", dado);
            break;

        case 3:
            printf("Posicao (0 a %d): ", L->tamanho);
            scanf("%d", &pos);
            printf("Valor: "); scanf("%d", &dado);
            inserir_posicao(L, pos, dado);
            break;

        case 4:
            exibir(L);
            break;

        case 5:
            exibir_reverso(L);
            break;

        case 6:
            printf("Valor a buscar: "); scanf("%d", &dado);
            if (buscar(L, dado))
                printf("[OK] Valor %d encontrado na lista.\n", dado);
            else
                printf("[INFO] Valor %d nao encontrado.\n", dado);
            break;

        case 7:
            printf("Valor atual: ");  scanf("%d", &dado);
            printf("Novo valor: ");   scanf("%d", &dado2);
            atualizar_valor(L, dado, dado2);
            break;

        case 8:
            printf("Posicao (0 a %d): ", L->tamanho - 1);
            scanf("%d", &pos);
            printf("Novo valor: "); scanf("%d", &dado);
            atualizar_posicao(L, pos, dado);
            break;

        case 9:
            printf("Valor a remover: "); scanf("%d", &dado);
            remover_valor(L, dado);
            break;

        case 10:
            printf("Posicao (0 a %d): ", L->tamanho - 1);
            scanf("%d", &pos);
            remover_posicao(L, pos);
            break;

        case 11:
            remover_inicio(L);
            break;

        case 12:
            remover_fim(L);
            break;

        case 0:
            printf("Encerrando...\n");
            break;

        default:
            printf("[ERRO] Opcao invalida.\n");
        }
    } while (opcao != 0);

    destruir_lista(L);
    return 0;
}