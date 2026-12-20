/*
  double e long double
 */

#include <bits/stdc++.h>

using namespace std;

int main() {

  ios::sync_with_stdio(0);
  cin.tie(0);

  double x = 0.9999;

  printf("%.9f\n", x);

  double y = 0.3 * 3 + 0.1;

  printf("%.20f", y);

  // por conta de arredondamento o valor de y é um pouco menor que 1
  // por conta disso é perigoso comparar números float com o operador de
  // igualdade
  // uma boa maneira de comparar float é essa abaixo
  if (abs(x - y) < 1e-9
    cout << "x e y são iguais" << "\n";

  return 0;
}
