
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

  int maior, input;
  cin >> maior;
  int j = 1;

  REP(i, 2, 101) {
    cin >> input;
    if (input > maior) {
      maior = input;
      j = i;
    }
  }

  cout << maior << endl;
  cout << j << endl;

  return 0;
}
