#include <bits/stdc++.h>
#include <iomanip>

using namespace std;

typedef long long ll;

typedef long long ll;

typedef pair<int, int> pi;
typedef vector<int> vi;
typedef vector<pair<int, int>> vpi;

#define F first
#define S second
#define PB push_back
#define MP make_pair

#define REP(i, a, b) for (int i = a; i <= b; i++)

int main() {

  ios::sync_with_stdio(0);
  cin.tie(0);

  double input;
  cin >> input;
  double taxa = 0.0;

  if (input <= 2000.00) {
    cout << "Isento" << "\n";
  } else if (input <= 3000.00 && input > 2000.00) {
    taxa = (input - 2000.00) * 0.08;
  } else if (input <= 4500.00 && input > 3000.00) {
    taxa = (1000.00 * 0.08) + (input - 3000.00) * 0.18;
  } else {
    taxa = (1000.00 * 0.08) + (1500.00 * 0.18) + (input - 4500.00) * 0.28;
  }
  if (taxa != 0.0) {
    cout << "R$ " << fixed << setprecision(2) << taxa << "\n";
  }
}
