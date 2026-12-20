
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

  int number;
  cin >> number;
  for (int i = 2; i <= number; i += 2) {

    int square = pow(i, 2);
    cout << i << "^" << 2 << " = " << square << endl;
  }

  return 0;
}
