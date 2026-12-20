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

  int x, y;
  int i, k;
  int count = 0;

  cin >> x >> y;

  if (x < y) {
    i = x;
    k = y;
  } else {
    i = y;
    k = x;
  }

  for (int j = i + 1; j < k; j++) {

    if (j % 2 != 0)
      count += j;
  }

  cout << count << endl;

  return 0;
}
