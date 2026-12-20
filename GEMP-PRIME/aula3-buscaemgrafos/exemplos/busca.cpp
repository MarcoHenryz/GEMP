#include <bits/stdc++.h>

/*
 * Flood fill se trata da ideia de ir preenchendo um grafo como se fosse um
 * fluxo Dois algoritmos principais: DFS - Busca em Profundidade - Mais fácil de
 * implementar e debugar BFS - Busca em Largura - mais difícil de implementar
 * Complexidade O (V + A) - onde V são vértices e A as arestas
 */

/*
DFS(vertice x)
  para todo V vizinho de X:
    se (componente[v] == -1):
      componente [V] = componente [X]
      DFS(V)

Para procurar os vizinhos de X, pode ser feito a matriz de adjacência,
checando-se existe uma aresta para todo vértice, quanto a lista de adjacência,
matriz e adjacencia fica O(n²), para entradas maiores que 10⁴ começa a ficar
inviável, visto que o máximo de operações em 1 segundo que podemos é 10⁸
*/

/*
BFS partindo do vértice x
array componente iniciado com -1 em tod suas casas

fial.insere(X)
componente[X] = valor

enquanto (fila.tamanho > 0) faça:

  //primeiro da vila
  v = fila.frente
  fila.remove_frente

  para todo Y vizinho de V, faça:
    se(componente[Y] = -1)
      componente[Y] = componente [V]
      fila.insere(Y)

*/

using namespace std;

int main(int argc, char *argv[]) { return 0; }
