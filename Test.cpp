#include "iostream"
#include <cstddef>
#include <map>
#include <string>

using namespace std;

int main() {
  map<int, int> m;
  m.insert(pair<int, int>(1, 2));
  cout << m[1] << endl;
}