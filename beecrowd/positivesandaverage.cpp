
#include <bits/stdc++.h>
#include <iomanip>
#include <ios>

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

  double input;
  double sum = 0.0;
  int countpos = 0;

  REP(i, 0, 6) {

    cin >> input;
    if (input >= 0) {
      countpos++;
      sum += input;
    }
  }

  cout << countpos << " valores positivos\n";
  cout << fixed << setprecision(1) << sum / (double)countpos << endl;
}
