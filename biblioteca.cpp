#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM 100

//estrutura que representa um livro
typedef struct Livro {
    int id;
    char titulo[100];
    char autor[100];
    struct Livro* prox;
} Livro;

//declaração da tabela
Livro* tabela[TAM];

int funcaoHash(int id) {
    return id % TAM;
}


//função para adicionar um novo livro
Livro* criarLivro(int id, char* titulo, char* autor) {
    Livro* novo = (Livro*) malloc(sizeof(Livro));
    novo->id = id;
    strcpy(novo->titulo, titulo);
    strcpy(novo->autor, autor);
    novo->prox = NULL;
    return novo;
}

//função para adicionar um livro na tabela hash
void inserirLivro(int id, char* titulo, char* autor) {
    int indice = funcaoHash(id);
    Livro* novo = criarLivro(id, titulo, autor);

    novo->prox = tabela[indice];
    tabela[indice] = novo;
}

//função para buscar um livro pelo número id
Livro* buscarLivro(int id) {
    int indice = funcaoHash(id);
    Livro* atual = tabela[indice];

    while (atual != NULL) {
        if (atual->id == id) {
            return atual;
        }
        atual = atual->prox;
    }
    return NULL;
}

int main() {
    for (int i = 0; i < TAM; i++) {
        tabela[i] = NULL;
    }

    inserirLivro(1, "A Elite", "Kiera Cass");
    inserirLivro(2, "As Quatro Estacoes", "Fernanda Witwytzky");
    inserirLivro(3, "O Duque e Eu", "Julia Quinn");
    inserirLivro(4, "A Parte que Falta", "Shel Silverstein");
    inserirLivro(5, "Alice no Pais das Maravilhas", "Lewis Carroll");

    int idBusca;

// função para solicitar ao usuário o id do livri
    printf("Digite o número de identificação do livro que deseja buscar: ");
    scanf("%d", &idBusca);

    Livro* resultado = buscarLivro(idBusca);

//função para verificar se o livro foi encontrado
    if (resultado != NULL) {
        printf("\nLivro encontrado!\n");
        printf("Titulo: %s\n", resultado->titulo);
        printf("Autor: %s\n", resultado->autor);
    } else {
        printf("\nLivro nao encontrado\n");
    }

    return 0;
}
