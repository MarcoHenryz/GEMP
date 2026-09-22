#include <bits/stdc++.h>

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

  string input;
  int entrada;
  vector<int> dias;
  vector<int> horarios;

  int d, h, m, s;

  REP(i, 0, 2) {
    cin >> input;
    cin >> entrada;
    dias.PB(entrada);
    cin >> entrada;
    horarios.PB(entrada);
    cin >> input;
    cin >> entrada;
    horarios.PB(entrada);
    cin >> input;
    cin >> entrada;
    horarios.PB(entrada);
  }

  if (horarios[5] >= horarios[2]) {
    s = horarios[5] - horarios[2];
  } else {
    s = 60 + horarios[5] - horarios[2];
    horarios[4] -= 1;
  }

  if (horarios[4] >= horarios[1]) {
    m = horarios[4] - horarios[1];
  } else {
    m = 60 + horarios[4] - horarios[1];
    horarios[3] -= 1;
  }

  if (horarios[3] >= horarios[0]) {
    h = horarios[3] - horarios[0];
  } else {
    h = 24 + horarios[3] - horarios[0];
    dias[1] -= 1;
  }

  d = dias[1] - dias[0];

  cout << d << " dia(s)" << endl;
  cout << h << " hora(s)" << endl;
  cout << m << " minuto(s)" << endl;
  cout << s << " segundo(s)" << endl;

  return 0;
}
