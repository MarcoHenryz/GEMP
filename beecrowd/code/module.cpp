#include <bits/stdc++.h>

using namespace std;

/*Alguns problemas pedem o resultado em módulo, porque o resultado real seria
 * muito grande e não caberia em 64 bits.*/

/*por exemplo o fatorial*/

int main() {

  long long x = 1;
  long long n = 10;
  int m = 2;

  for (int i = 2; i < n; i++)
    x = (x * i) % m;

  cout << x % m << "\n";

  // Caso tenhamos subtração e de negativo
  x = x % m;

  if (x < 0)
    x += m;

  return 0;
}
