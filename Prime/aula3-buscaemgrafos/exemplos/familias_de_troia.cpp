#include <bits/stdc++.h>

// Exercício de encontrar as componentes conexas do grafo

using namespace std;

#define MAXN 500050

int n, m;
int componente[MAXN];
vector<int> lista[MAXN];

void dfs(int x) {

  for (int i = 0; i < (int)lista[x].size(); i++) {

    int v = lista[x][i];

    if (componente[v] == -1) {
      componente[v] = componente[x];
      dfs(v);
    }
  }
}

int main(int argc, char *argv[]) {

  scanf("%d %d", &n, &m);

  for (int i = 1; i <= n; i++)
    componente[i] = -1; // inicializamos as componentes

  for (int i = 1; i <= m; i++) {

    int a, b;
    scanf("%d %d", &a, &b);

    // adicionamos cada um a lista do outro
    lista[a].push_back(b);
    lista[b].push_back(a);
  }

  int numero_componentes = 0;
  for (int i = 1; i <= n; i++) {

    if (componente[i] == -1) { // i ainda não tem componente

      // começaremos uma dfs a partir de i
      // assim, i será o começo de uma nova componente

      numero_componentes++;
      componente[i] = numero_componentes;

      dfs(i);
    }
  }

  printf("%d\n", numero_componentes);

  // Note que, por simplicidade, não precisávemos ter guardado a componente
  // a que cada vértice pertence
  // Simplementes poderíamos ter vguardado se um vértice já tinha sido visitado
  // ou não. É o que normalmente é feito, já que o problema não pede as
  // componentes de cada vértice essa abordagem é mais completa.

  return 0;
}
