// Biblioteca padrão de entrada e saída
// Usamos para printf()
#include <stdio.h>

// Biblioteca padrão do C
// Usamos para funções gerais do sistema
#include <stdlib.h>

// Define uma constante chamada MAX
// O valor da fila será 5 posições
#define MAX 5


// ======================================================
// STRUCT DA PESSOA
// ======================================================

// Aqui estamos criando um "molde"
// chamado Exercicio_fila.
//
// Esse molde representa uma pessoa.
//
// typedef permite criar um apelido.
// Então ao invés de escrever:
// struct Exercicio_fila
//
// Podemos apenas escrever:
// Pessoa

typedef struct Exercicio_fila {

    // Vetor de caracteres para armazenar o nome
    // Pode guardar até 29 letras + '\0'
    char nome[30];

    // Variável inteira para idade
    int idade;

} Pessoa;


// ======================================================
// STRUCT DA FILA
// ======================================================

// Essa struct representa a FILA inteira

typedef struct {

    // Vetor que armazenará pessoas
    // O tamanho será MAX (5)
    Pessoa itens[MAX];

    // Marca onde começa a fila
    int inicio;

    // Marca onde será feita a próxima inserção
    int fim;

    // Quantidade total de elementos
    int total;

} Fila;


// ======================================================
// PROTÓTIPOS DAS FUNÇÕES
// ======================================================

// Protótipos servem para avisar ao compilador
// que essas funções existirão mais abaixo.

// Inicializa a fila
void inicializarFila(Fila *f);

// Verifica se a fila está cheia
int filaCheia(Fila *f);

// Verifica se a fila está vazia
int filaVazia(Fila *f);

// Insere uma pessoa na fila
void inserir(Fila *f, Pessoa p);

// Remove uma pessoa da fila
void remover(Fila *f, Pessoa *p);

// Mostra todos os elementos
void mostrarFila(Fila *f);


// ======================================================
// FUNÇÃO PRINCIPAL
// ======================================================

int main() {

    // Cria uma variável do tipo fila
    Fila f;

    // Inicializa a fila
    // Passamos o endereço usando &
    inicializarFila(&f);


    // ==================================================
    // CRIANDO PESSOAS
    // ==================================================

    Pessoa p1 = {"João", 25};
    Pessoa p2 = {"Maria", 30};
    Pessoa p3 = {"Abraão", 45};
    Pessoa p4 = {"Elainne", 41};
    Pessoa p5 = {"Davi", 9};


    // ==================================================
    // INSERINDO NA FILA
    // ==================================================

    inserir(&f, p1);
    inserir(&f, p2);
    inserir(&f, p3);
    inserir(&f, p4);
    inserir(&f, p5);


    // Mostra a fila antes das remoções
    mostrarFila(&f);


    // ==================================================
    // REMOVENDO DA FILA
    // ==================================================

    // Variável que armazenará a pessoa removida
    Pessoa removida;

    // Remove o primeiro elemento
    remover(&f, &removida);

    // Remove mais um elemento
    remover(&f, &removida);


    // Mostra a última pessoa removida
    printf("Pessoa removida: %s, %d\n",
           removida.nome,
           removida.idade);


    // Mostra a fila depois da remoção
    mostrarFila(&f);


    return 0;
}


// ======================================================
// FUNÇÃO PARA INICIALIZAR A FILA
// ======================================================

void inicializarFila(Fila *f) {

    // Início começa na posição 0
    f->inicio = 0;

    // Fim começa na posição 0
    f->fim = 0;

    // Total começa zerado
    f->total = 0;
}


// ======================================================
// VERIFICA SE A FILA ESTÁ CHEIA
// ======================================================

int filaCheia(Fila *f) {

    // Retorna verdadeiro se total == MAX
    return f->total == MAX;
}


// ======================================================
// VERIFICA SE A FILA ESTÁ VAZIA
// ======================================================

int filaVazia(Fila *f) {

    // Retorna verdadeiro se total == 0
    return f->total == 0;
}


// ======================================================
// FUNÇÃO INSERIR
// ======================================================

void inserir(Fila *f, Pessoa p) {

    // Verifica se a fila está cheia
    if (f->total == MAX) {

        printf("Fila cheia. Não é possível inserir.\n");

        // Sai da função
        return;
    }


    // Coloca a pessoa na posição "fim"
    f->itens[f->fim] = p;


    // Atualiza o fim
    //
    // O operador % faz a fila ser circular
    //
    // Exemplo:
    // Se MAX = 5
    //
    // 0 1 2 3 4
    //
    // Depois do 4 ele volta para 0
    f->fim = (f->fim + 1) % MAX;


    // Aumenta a quantidade de elementos
    f->total++;
}


// ======================================================
// FUNÇÃO REMOVER
// ======================================================

void remover(Fila *f, Pessoa *p) {

    // Verifica se a fila está vazia
    if (filaVazia(f)) {

        printf("Fila vazia. Não é possível remover.\n");

        return;
    }


    // Copia o elemento removido
    // para a variável apontada por p
    *p = f->itens[f->inicio];


    // Move o início para frente
    //
    // Também usando fila circular
    f->inicio = (f->inicio + 1) % MAX;


    // Diminui a quantidade total
    f->total--;
}


// ======================================================
// MOSTRAR FILA
// ======================================================

void mostrarFila(Fila *f) {

    printf("Fila: ");

    // i controla quantos elementos serão exibidos
    //
    // idx percorre as posições reais da fila
    //
    // Como a fila é circular,
    // usamos % MAX
    for (

        int i = 0,
            idx = f->inicio;

        i < f->total;

        i++,
        idx = (idx + 1) % MAX
    ) {

        printf("[%s, %d] ",
               f->itens[idx].nome,
               f->itens[idx].idade);
    }

    printf("\n");
}