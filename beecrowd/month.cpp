
#include <bits/stdc++.h>

using namespace std;

// definindo datatypes
//
typedef long long ll;

typedef pair<int, int> pi;
typedef vector<int> vi;

#define F first
#define S second
#define PB push_back
#define MP make_pair

#define REP(i, a, b) for (int i = a; i <= b; i++)

int main() {

  ios::sync_with_stdio(0);
  cin.tie(0);

  int month;
  cin >> month;

  switch (month) {

  case 1:
    cout << "January\n";
    break;
  case 2:
    cout << "February\n";
    break;
  case 3:
    cout << "March\n";
    break;
  case 4:
    cout << "April\n";
    break;
  case 5:
    cout << "May\n";
    break;
  case 6:
    cout << "June\n";
    break;
  case 7:
    cout << "July\n";
    break;
  case 8:
    cout << "August\n";
    break;
  case 9:
    cout << "September\n";
    break;
  case 10:
    cout << "October\n";
    break;
  case 11:
    cout << "November\n";
    break;
  case 12:
    cout << "December\n";
    break;
  }

  return 0;
}
