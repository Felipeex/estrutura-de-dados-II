struct Pilha {
  Tree *tree;
  struct Pilha *proximo;
}; typedef struct Pilha Pilha;

void init(Pilha **pilha) {
  *pilha = NULL;
}

void push(Pilha **pilha, Tree *tree) {
  Pilha *novo = (Pilha*) malloc(sizeof(Pilha));

  novo->tree = tree;
  novo->proximo = *pilha;

  *pilha = novo;
}

void pop(Pilha **pilha, Tree **tree) {
  Pilha *aux = *pilha;

  if (*pilha != NULL) {
    *pilha = (*pilha)->proximo;

    *tree = aux->tree;
    free(aux);
  }
}

char isEmpty(Pilha *pilha) {
  return pilha == NULL;
}