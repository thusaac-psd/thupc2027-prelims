#include <bits/stdc++.h>

/*
 */
using ll = long long;

template <typename T> std::ostream &operator<<(std::ostream &os, const std::vector<T> &v) {
    os << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i)
            os << ", ";
        os << v[i];
    }
    os << "]\n";
    return os;
}

std::string query(std::vector<std::pair<int, int>> &q) {

    std::cout << q.size() << "\n";

    for (int i = 0; i < q.size(); i++) {
        std::cout << q[i].first << " " << q[i].second << "\n";
    }

    std::cout.flush();
    std::string reply;
    std::cin >> reply;
    return reply;
}

void solve() {
    int n;
    std::cin >> n;
    if (n == 2) {
        std::vector<std::pair<int, int>> q;
        q.push_back({1, 1});
        std::string reply = query(q);
        if (reply[0] == '1') {
            std::cout << "1" << std::endl;
        } else {
            std::cout << "2" << std::endl;
        }
        return;
    }

    int m = (n + 1) / 2;
    int len = (n + 1) / 2;

    std::vector<std::pair<int, int>> q;
    for (int i = 1; i <= m; i++) {
        q.push_back({i, i + len - 1});
    }

    std::string reply = query(q);

    int res = 0;
    int sum = 0;
    int firstOneIdx = -1;
    for (int i = 0; i < reply.length(); i++) {
        if (reply[i] == '1') {
            sum++;
            if (firstOneIdx == -1) {
                firstOneIdx = i + 1;
            }
        }
    }

    if (firstOneIdx == 1) {
        res = sum;
    } else {
        if (n % 2 == 0) {
            res = n - sum;
        } else {
            res = n + 1 - sum;
        }
    }

    std::cout << res << std::endl;
    std::cout.flush();
}

int main() {

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
    int t = 1;

    while (t--) {
        solve();
    }
    return 0;
}