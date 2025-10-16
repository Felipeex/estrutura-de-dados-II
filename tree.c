#include <stdio.h>
#include <stdlib.h>

struct Tree {
  int numero;
  struct Tree *esquerda, *direita;
}; typedef struct Tree Tree;

void buscarNo(Tree *tree, int numero, Tree **no) {
  if (tree != NULL) {
    if (tree->numero == numero) {
      *no = tree;
    } else {
      buscarNo(tree->esquerda, numero, &*no);

      if (*no == NULL) {
        buscarNo(tree->direita, numero, &*no);
      }
    }
  }
}

void retornarPai(Tree *tree, int numero, Tree **pai) {
  if (tree != NULL) {
    if ((tree->esquerda && tree->esquerda->numero == numero) || 
        (tree->direita && tree->direita->numero == numero)) {
      *pai = tree;
    } else {      
      retornarPai(tree->esquerda, numero, &*pai);

      if (*pai == NULL) {
        retornarPai(tree->direita, numero, &*pai);
      }
    }
  }
}

void profundidadeNo(Tree *tree, int no_numero, int *profundidade, int *nivel) {
  if (tree != NULL) {
    if (tree->numero == no_numero) {
      *profundidade = *nivel;
    } else {
      // empilha
      *nivel += 1;
      profundidadeNo(tree->esquerda, no_numero, &*profundidade, &*nivel);
      // desempilha
      *nivel -= 1;

      if (*profundidade == 0) {
        // empilha
        *nivel += 1;
        profundidadeNo(tree->direita, no_numero, &*profundidade, &*nivel);
        // desempilha
        *nivel -= 1;
      }
    }
  }
}

void inserir(Tree **tree, int numero, int pai_numero, char dir) {
  Tree *pai = NULL;
  Tree *no = (Tree*) malloc(sizeof(Tree));

  no->numero = numero;
  no->direita = no->esquerda = NULL;

  if (*tree == NULL) {
    *tree = no;
  } else {
    buscarNo(*tree, pai_numero, &pai);

    if (pai != NULL) {
      if (dir == 'e') {
        pai->esquerda = no;
      } else if (dir == 'd') {
        pai->direita = no;
      }
    }
  }
}



void exibir(Tree *tree) {
  if (tree != NULL) {
    printf("%d", tree->numero);

    // entra
    if (tree->esquerda != NULL || tree->direita) {
      printf(" (");
    }

    exibir(tree->esquerda);

    // volta
    if (tree->esquerda != NULL || tree->direita) {
      printf(") ");
    }

    exibir(tree->direita);
  }
}

int main() {
  Tree * tree = NULL;

  inserir(&tree, 1, 0, ' ');
    inserir(&tree, 2, 1, 'e');
      inserir(&tree, 6, 2, 'e');
      inserir(&tree, 8, 2, 'd');
    inserir(&tree, 4, 1, 'd');
      inserir(&tree, 10, 4, 'e');
      inserir(&tree, 12, 4, 'd');

  exibir(tree);
  // (1 (2 (6 8)) (4 (10 12)))

  int profundidade = 0, nivel = 1;
  profundidadeNo(tree, 12, &profundidade, &nivel);
  printf("\nProfundidade do 12 = %i\n", profundidade);

  Tree *pai = NULL;
  retornarPai(tree, 12, &pai);
  printf("\nPai do 12 = %i\n", pai->numero);
}