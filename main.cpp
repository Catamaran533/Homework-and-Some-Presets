#include <bits/stdc++.h>
#include "UnorderedMap.h"
using namespace std;

signed main() {
    UnorderedMap<string, int> m;
    int n;
    cin >> n;
    string s;
    while (n--) {
        cin >> s;
        if (m.contains(s) == false) {
            m.insert(s, 1);
        } else {
            m.update(s, m.get(s) + 1);
        }
    }
    for (auto [a, b] : m.get_all()) {
        cout << a << ": " << b << '\n';
    }

}