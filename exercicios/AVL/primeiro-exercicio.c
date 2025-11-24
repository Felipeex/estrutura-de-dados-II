#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

struct Tree {
  int info;
  struct Tree *esquerda, *direita;
}; typedef struct Tree Tree;

void insere(Tree **tree, int info);
int altura(Tree *tree);

int main() {
  Tree *tree = NULL;
}

void insere(Tree **tree, int info) {
  Tree *p, *ant;
  int fatorDeBalanceamento, fatorDeBalanceamentoFilho;

  if (*tree == NULL) {
    *tree = criaNo(info);
  } else {
    p = *tree;

    while (p != NULL) {
      ant = p;

      if (info < p->info) {
        p = p->esquerda;
      } else {
        p = p->direita;
      }
    }

    if (info < ant->info) {
      ant->esquerda = criaNo(info);
    } else {
      ant->direita = criaNo(info);
    }

    fatorDeBalanceamento = altura((*tree)->direita) - altura((*tree)->esquerda);

    if (fatorDeBalanceamento == -2 || fatorDeBalanceamento == 2) {
      if (fatorDeBalanceamento == 2) {
        fatorDeBalanceamentoFilho = altura((*tree)->direita->direita) - altura((*tree)->direita->esquerda);

        if (fatorDeBalanceamentoFilho == 1) { // (2)(1)
          rotacaoEsquerda(&*tree);
        } else { // (2)(-1)
          rotacaoDireita(&(*tree)->direita);
          rotacaoEsquerda(&*tree);
        }
      } else {
        fatorDeBalanceamentoFilho = altura((*tree)->esquerda->direita) - altura((*tree)->esquerda->esquerda);

        if (fatorDeBalanceamento == -1) { // (-2)(-1)
          rotacaoDireita(&*tree);
        } else { // (-2)(1)
          rotacaoEsquerda(&(*tree)->esquerda);
          rotacaoDireita(&*tree);
        }
      }
    }
  }
}

int altura(Tree *tree) {
  Fila *fila, *aux;
  int altura = 0, tamanho;

  init(&fila);
  enqueue(&fila, tree);

  while (!isEmpty(&fila)) {
    tamanho = tamanhoFila(&fila);
    altura++;

    for (int i = 0; i < tamanho; i++) {
      dequeue(&fila, &aux);

      if(aux->esquerda != NULL) {
        enqueue(&fila, aux->esquerda);
      }

      if(aux->direita != NULL) {
        enqueue(&fila, aux->direita);
      }
    }
  }

  return altura;
}