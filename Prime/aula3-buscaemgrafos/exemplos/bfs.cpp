#include <bits/stdc++.h>

using namespace std;

#define N 1000

queue<int> q;
bool visited[N];
int distancia[N];
vector<int> adj[N];

void bfs(int x) {

  visited[x] = true;
  distancia[x] = 0;
  q.push(x);
  while (!q.empty()) {
    int s = q.front();
    q.pop();

    for (auto u : adj[s]) {

      if (visited[u])
        continue;
      visited[u] = true;
      distancia[u] = distancia[s] + 1;
      q.push(u);
    }
  }
}

int main(int argc, char *argv[]) { return 0; }
