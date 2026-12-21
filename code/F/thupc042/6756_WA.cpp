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

struct Node {
    ll value;
    int index;
    bool operator<(const Node &node) const {
        if (value == node.value) {
            return index > node.index;
        }
        return value > node.value;
    }
};

struct Opteration {
    int type, i, j, k;
};

void solve() {

    int n;
    std::cin >> n;
    std::vector<ll> a(n, 0);

    std::priority_queue<Node> pq;
    for (int i = 0; i < n; i++) {
        std::cin >> a[i];
        pq.push(Node{a[i], i + 1});
    }

    bool success = true;

    std::vector<Node> tmp;
    std::vector<Opteration> opts;

    while (!pq.empty()) {

        tmp.clear();
        auto cur = pq.top();
        tmp.push_back(cur);
        pq.pop();

        while (!pq.empty() && pq.top().value == cur.value) {
            tmp.push_back(pq.top());
            pq.pop();
        }

        // for (int i = 0; i < tmp.size(); i++) {
        //     std::cout << "value: " << tmp[i].value << ", index: " << tmp[i].index << std::endl;
        // }

        if (tmp.size() == 1 && !pq.empty()) {
            success = false;
            break;
        }

        if (tmp.size() == 1 && pq.empty()) {
            break;
        }

        // tmp.size() >= 2

        int idx = 0;
        while (idx < tmp.size()) {

            if (idx == 0 && tmp.size() % 2 == 1) {
                // tmp.size() >= 3
                opts.push_back(Opteration{3, tmp[idx].index, tmp[idx + 1].index, tmp[idx + 2].index});

                pq.push(Node{3LL * tmp[idx].value, tmp[idx].index});
                idx += 3;
            } else {
                opts.push_back(Opteration{2, tmp[idx].index, tmp[idx + 1].index, 0});
                pq.push(Node{2LL * tmp[idx].value, tmp[idx].index});
                idx += 2;
            }
        }
    }

    if (success) {
        std::cout << "Yes\n";
        std::cout << opts.size() << "\n";
        for (int i = 0; i < opts.size(); i++) {
            if (opts[i].type == 2) {
                std::cout << "2" << " " << opts[i].i << " " << opts[i].j << "\n";
            } else {
                std::cout << "3" << " " << opts[i].i << " " << opts[i].j << " " << opts[i].k << "\n";
            }
        }
    } else {
        std::cout << "No\n";
    }
}

int main() {

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);

    int t = 1;
    std::cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}