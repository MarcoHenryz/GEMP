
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
  int count = 0;

  REP(i, 0, 5) {
    cin >> input;
    if (input % 2 == 0) {
      count++;
    }
  }

  cout << count << " valores pares\n";

  return 0;
}
