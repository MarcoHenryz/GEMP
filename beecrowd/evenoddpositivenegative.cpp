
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

  ios::sync_with_stdio(0);
  cin.tie(0);

  int input;
  int countpos = 0, countneg = 0, countodd = 0, counteven = 0;

  REP(i, 0, 5) {

    cin >> input;
    if (input % 2 == 0) {
      countodd++;
    } else {
      counteven++;
    }
    if (input > 0) {
      countpos++;
    } else if (input < 0) {
      countneg++;
    }
  }

  cout << countodd << " valor(es) par(es)\n";
  cout << counteven << " valor(es) impar(es)\n";
  cout << countpos << " valor(es) positivo(s)\n";
  cout << countneg << " valor(es) negativo(s)\n";

  return 0;
}
