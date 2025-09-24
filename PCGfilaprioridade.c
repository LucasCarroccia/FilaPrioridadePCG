#include <stdio.h>
#include <stdlib.h>

// Variavel global que armazena o numero total de pedidos inseridos.
// Utilizamos para considerar a "ordem de chegada" de cada pedido.
int contadorPedidos = 0;

// Definimos a estrutura de um no da fila.
typedef struct no{
    int distancia;          // Distancia do pedido em metros
    int ordem;              // Numero de chegada (ordem de insercao)
    struct no *proximo;     // Ponteiro para o proximo no da fila
}No;

// Funcao para inserir um pedido na fila
void inserir_na_fila(No **fila, int distancia) {
    No *aux, *novo = malloc(sizeof(No)); // Cria novo no
    if (!novo) return; // Verifica se malloc falhar, retorna sem inserir

    contadorPedidos++;             // Incrementa contador global
    novo->distancia = distancia;   // Atribui a distancia informada
    novo->ordem = contadorPedidos; // Registra a ordem de chegada
    novo->proximo = NULL;          // Ultimo no da fila sempre aponta para NULL

    if (*fila == NULL) {           // Se a fila estiver vazia
        *fila = novo;              // O novo no vira o primeiro da fila
    } else {                       // Caso contrario
        aux = *fila;
        while (aux->proximo)       // Verificar ate o ultimo no
            aux = aux->proximo;
        aux->proximo = novo;       // Insere o novo no no final
    }
}

// Funcao para imprimir os pedidos prioritarios (distancia < 800)
void imprimir_prioridades(No *fila){
    while(fila){
        if(fila->distancia < 800) {
            printf("Pedido #%d | Distancia: %d metros\n", fila->ordem, fila->distancia);
        }
        fila = fila->proximo; // Avanca para o proximo no (prioridade)
    }
}

// Funcao para imprimir os demais pedidos (distancia > 800)
void imprimir_resto(No *fila){
    while(fila){
        if(fila->distancia > 800) {
            printf("Pedido #%d | Distancia: %d metros\n", fila->ordem, fila->distancia);
        }
        fila = fila->proximo; // Avanca para o proximo no (fora da prioridade)
    }
}

// Funcao que imprime a fila inteira
void imprimir_fila(No *fila){
    imprimir_prioridades(fila); // Primeiro os prioritarios (<800m)
    imprimir_resto(fila);       // Depois os demais (>800m)
}

int main () {
    No *fila = NULL; // Ponteiro inicial da fila
    int opcao, distancia;

    // Loop do menu principal
    do{
        printf("Bem vindo ao gerenciador de pedidos!\n");
        printf("1 - Inserir pedido\n");
        printf("2 - Ver pedidos\n");
        printf("3 - Encerrar programa\n");
        scanf("%d", &opcao);

        switch(opcao){
        case 1:
            // Insere um novo pedido com a distancia informada
            printf("Digite a distancia do pedido:\n");
            scanf("%d", &distancia);
            inserir_na_fila(&fila, distancia);
            break;
        case 2:
            // Mostra a fila (primeiro prioridades, depois o resto)
            imprimir_fila(fila);
            break;
        }
    }
    while (opcao !=3); // Encerra apenas se opcao = 3

    return 0;
}
