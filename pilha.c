#include <stdio.h>
#include <string.h>

#define MAX 50
#define TAM 100

struct Chamado {
    int  id;
    char cliente[TAM];
    char problema[TAM];
};
struct Pilha {
    struct Chamado dados[MAX];
    int topo;
};

void pilha_inicializar(struct Pilha *p) { p->topo = -1; }
int  pilha_vazia(struct Pilha *p)       { return p->topo == -1; }

void push(struct Pilha *p, struct Chamado c) {
    if (p->topo == MAX - 1) { printf("Pilha cheia\n"); return; }
    p->dados[++p->topo] = c;
    printf("Chamado #%d registrado no historico.\n", c.id);
}

void pop(struct Pilha *p) {
    if (p->topo == -1) { printf("Pilha vazia\n"); return; }
    struct Chamado c = p->dados[p->topo--];
    printf("Desfeito: #%d | %s | %s\n", c.id, c.cliente, c.problema);
}

void pilha_exibir(struct Pilha *p) {
    if (pilha_vazia(p)) { printf("Historico vazio!\n"); return; }
    printf("\n--- HISTORICO ---\n");
    for (int i = p->topo; i >= 0; i--)
        printf("[%d] #%d | %s | %s\n", p->topo - i + 1, p->dados[i].id, p->dados[i].cliente, p->dados[i].problema);
}
struct Fila {
    struct Chamado dados[MAX];
    int inicio;
    int fim;
};

void fila_inicializar(struct Fila *f) { f->inicio = 0; f->fim = -1; }
int  fila_vazia(struct Fila *f)       { return f->inicio > f->fim; }

void enqueue(struct Fila *f, struct Chamado c) {
    if (f->fim == MAX - 1) { printf("Fila cheia\n"); return; }
    f->dados[++f->fim] = c;
    printf("Chamado #%d de '%s' adicionado a fila.\n", c.id, c.cliente);
}

void dequeue(struct Fila *f) {
    if (f->inicio > f->fim) { printf("Fila vazia\n"); return; }
    struct Chamado c = f->dados[f->inicio++];
    printf("Atendendo: #%d | %s | %s\n", c.id, c.cliente, c.problema);
}

void fila_exibir(struct Fila *f) {
    if (fila_vazia(f)) { printf("Nenhum chamado na fila!\n"); return; }
    printf("\n--- FILA DE ESPERA ---\n");
    for (int i = f->inicio; i <= f->fim; i++)
        printf("[%d] #%d | %s | %s\n", i - f->inicio + 1, f->dados[i].id, f->dados[i].cliente, f->dados[i].problema);
}
void ler_chamado(struct Chamado *c, int id) {
    c->id = id;
    printf("Cliente: ");  fgets(c->cliente,  TAM, stdin); c->cliente[strcspn(c->cliente,   "\n")] = '\0';
    printf("Problema: "); fgets(c->problema, TAM, stdin); c->problema[strcspn(c->problema, "\n")] = '\0';
}
int main() {
    struct Pilha historico;
    struct Fila  chamados;
    pilha_inicializar(&historico);
    fila_inicializar(&chamados);

    int opcao, id = 1;

    do {
        printf("\n=== SUPORTE TECNICO ===\n");
        printf("1. Abrir chamado\n");
        printf("2. Atender proximo\n");
        printf("3. Ver fila\n");
        printf("4. Desfazer atendimento\n");
        printf("5. Ver historico\n");
        printf("0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        getchar();

        if (opcao == 1) {
            struct Chamado c;
            ler_chamado(&c, id++);
            enqueue(&chamados, c);
        } else if (opcao == 2) {
            if (!fila_vazia(&chamados)) {
                struct Chamado c = chamados.dados[chamados.inicio];
                dequeue(&chamados);
                push(&historico, c);
            } else {
                printf("Fila vazia!\n");
            }
        } else if (opcao == 3) {
            fila_exibir(&chamados);
        } else if (opcao == 4) {
            pop(&historico);
        } else if (opcao == 5) {
            pilha_exibir(&historico);
        }

    } while (opcao != 0);

    printf("Encerrado.\n");
    return 0;
}