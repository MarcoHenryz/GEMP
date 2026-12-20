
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
  double f1, f2, f3;

  REP(i, 0, n) {

    cin >> f1 >> f2 >> f3;
    cout << fixed << setprecision(1) << (f1 * 2.0 + f2 * 3.0 + f3 * 5.0) / 10.0
         << "\n";
  }

  return 0;
}
