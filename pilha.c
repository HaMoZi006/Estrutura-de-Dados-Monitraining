#include <stdio.h>
#include <string.h>

#define MAX 1000

typedef struct {
    char itens[MAX];
    int topo;
} Pilha;

void inicializar(Pilha *p) {
    p->topo = -1;
}

int vazia(Pilha *p) {
    return p->topo == -1;
}

void push(Pilha *p, char c) {
    p->itens[++p->topo] = c;
}

char pop(Pilha *p) {
    return p->itens[p->topo--];
}

int combina(char aberto, char fechado) {
    return (aberto == '(' && fechado == ')') ||
           (aberto == '[' && fechado == ']') ||
           (aberto == '{' && fechado == '}');
}

int main() {

    char texto[MAX];
    Pilha pilha;

    inicializar(&pilha);

    printf("Digite a expressao: ");
    scanf(" %[^\n]", texto);

    for (int i = 0; i < strlen(texto); i++) {

        char c = texto[i];

        if (c == '(' || c == '[' || c == '{') {
            push(&pilha, c);
        }

        else if (c == ')' || c == ']' || c == '}') {

            if (vazia(&pilha)) {
                printf("Erro: fechamento sem abertura.\n");
                return 1;
            }

            char topo = pop(&pilha);

            if (!combina(topo, c)) {
                printf("Erro: estruturas desbalanceadas.\n");
                return 1;
            }
        }
    }

    if (vazia(&pilha)) {
        printf("Expressão correta");
    } else {
        printf("Tem coisa errada aí, mano.");
    }

    return 0;
}