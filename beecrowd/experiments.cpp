
#include <bits/stdc++.h>
#include <iomanip>

using namespace std;

// definindo datatypes
//
typedef long long ll;

typedef pair<int, int> pi;
typedef vector<int> vi;
typedef vector<pair<int, int>> vpi;

#define F first
#define S second
#define PB push_back
#define MP make_pair

#define REP(i, a, b) for (int i = a; i < b; i++)

int main() {

  int n;
  cin >> n;
  int amount;
  char typeanimal;
  int countcobaias = 0, countcoelhos = 0, countratos = 0, countsapos = 0;

  REP(i, 0, n) {
    cin >> amount >> typeanimal;
    countcobaias += amount;
    switch (typeanimal) {

    case 'C':
      countcoelhos += amount;
      break;
    case 'R':
      countratos += amount;
      break;
    case 'S':
      countsapos += amount;
      break;
    }
  }

  cout << "Total: " << countcobaias << " cobaias" << endl;
  cout << "Total de coelhos: " << countcoelhos << endl;
  cout << "Total de ratos: " << countratos << endl;
  cout << "Total de sapos: " << countsapos << endl;
  cout << "Percentual de coelhos: " << fixed << setprecision(2)
       << double(countcoelhos) / double(countcobaias) * 100.0 << " %" << endl;
  cout << "Percentual de ratos: " << fixed << setprecision(2)
       << double(countratos) / double(countcobaias) * 100.0 << " %" << endl;
  cout << "Percentual de sapos: " << fixed << setprecision(2)
       << double(countsapos) / double(countcobaias) * 100.0 << " %" << endl;

  return 0;
}
