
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

  ll number;
  ll input;
  cin >> number;

  REP(i, 0, number) {

    cin >> input;
    if (input == 0) {
      cout << "NULL\n";
      continue;
    }
    if (input % 2 == 0) {
      cout << "EVEN ";
    } else {
      cout << "ODD ";
    }
    if (input < 0) {
      cout << "NEGATIVE\n";
    } else if (input > 0) {
      cout << "POSITIVE\n";
    }
  }

  return 0;
}
