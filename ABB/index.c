#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>


struct Tree {
  int info;
  struct Tree * direita, * esquerda;
}; typedef struct Tree Tree;

#include "./TADs/pilha.c"

void insere(Tree **raiz, int info);
void exibirPreOrdem(Tree *raiz);
void exibirPreOrdemSegundaForma(Tree *raiz);
void exibirInOrdem(Tree *raiz);
Tree * criaNo(int info);


int main() {
  Tree *tree = NULL;

  insere(&tree, 10);
    insere(&tree, 7);
      insere(&tree, 6);
      insere(&tree, 8);
    insere(&tree, 15);
      insere(&tree, 13);
      insere(&tree, 17);

  printf("Pre: ");
  exibirPreOrdem(tree);

/*   printf("\n");
  printf("Pre (Segunda forma): ");
  exibirPreOrdemSegundaForma(tree); */

  printf("\n");
  printf("In: ");
  exibirInOrdem(tree);
}

void insere(Tree **raiz, int info) {
  Tree *ant, *p;

  if (*raiz == NULL) {
    *raiz = criaNo(info);
  } else {
    p = *raiz;

    while(p != NULL) {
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
  }
}

void exibirPreOrdem(Tree *raiz) {
  Pilha *pilha;
  init(&pilha);

  push(&pilha, raiz);

  while(!isEmpty(pilha)) {
    if (raiz != NULL) {
      pop(&pilha, &raiz);

      while(raiz != NULL) {
        printf("%d ", raiz->info);

        push(&pilha, raiz);
        raiz = raiz->esquerda;
      }
    }

    pop(&pilha, &raiz);
    raiz = raiz->direita;

    if (raiz != NULL) {
      push(&pilha, raiz);
    }
  }
}

void exibirPreOrdemSegundaForma(Tree *raiz) {
  Pilha *pilha;
  init(&pilha);

  push(&pilha, raiz);

  while(!isEmpty(pilha)) {
    pop(&pilha, &raiz);
    printf("%d ", raiz->info);

    if (raiz->direita != NULL)
      push(&pilha, raiz->direita);

    if (raiz->esquerda != NULL)
      push(&pilha, raiz->esquerda);
  }
}

void exibirInOrdem(Tree *raiz) {
  Pilha *pilha;
  init(&pilha);

  push(&pilha, raiz);

  while(!isEmpty(pilha)) {
    if (raiz != NULL) {
      pop(&pilha, &raiz);

      while(raiz != NULL) {
        push(&pilha, raiz);
        raiz = raiz->esquerda;
      }
    }

    pop(&pilha, &raiz);
    printf("%d ", raiz->info);
    raiz = raiz->direita;

    if (raiz != NULL) {
      push(&pilha, raiz);
    }
  }
}

Tree * criaNo(int info) {
  Tree * novo = (Tree*) malloc(sizeof(Tree));

  novo->info = info;
  novo->esquerda = novo->direita = NULL;  

  return novo;
}