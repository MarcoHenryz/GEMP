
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
  cin >> number;
  ll input;
  int count1 = 0, count2 = 0;

  REP(i, 0, number) {
    cin >> input;
    if (input >= 10 && input <= 20) {
      count1++;
    } else {
      count2++;
    }
  }

  cout << count1 << " in\n";
  cout << count2 << " out\n";

  return 0;
}
