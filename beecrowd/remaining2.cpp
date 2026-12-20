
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

  int n;
  cin >> n;

  REP(i, 1, 10001) {

    if (i % n == 2) {
      cout << i << endl;
    }
  }

  return 0;
}
