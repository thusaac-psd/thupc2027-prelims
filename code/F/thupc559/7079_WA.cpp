#include <bits/stdc++.h>

namespace Solution {
    int n;
    long long sum;

    void Solve() {
        sum = n = 0;
        std::map <long long, std::vector <int>> bkt;
        std::vector <std::vector <int>> ans;

        scanf("%d",&n);
        for (int i = 1; i <= n; i++) {
            long long x;
            scanf("%lld",&x);
            sum += x, bkt[x].push_back(i);
        }
        if (sum % 2 != 0 && sum % 3 != 0) { printf("No\n"); return; }

        for (auto it = bkt.begin(); it != bkt.end(); it++) {
            long long v = it->first;
            auto& S = it->second;
            if (v == sum && (int)S.size() == 1) continue;
            if (v != sum && (int)S.size() == 1) { printf("No\n"); return; }
            long long num = (int)S.size(), a = num / 3, b = num % 3;
            if (b == 1) {
                a--;
                for (int hyl = 1; hyl <= 2; hyl++) {
                    int i = S.back(); S.pop_back();
                    int j = S.back(); S.pop_back();
                    ans.push_back({2,i,j}), bkt[2ll*v].push_back(std::min(i,j));
                }
            } else if (b == 2) {
                int i = S.back(); S.pop_back();
                int j = S.back(); S.pop_back();
                ans.push_back({2,i,j}), bkt[2ll*v].push_back(std::min(i,j));
            }
            for (int hyl = 1; hyl <= a; hyl++) {
                int i = S.back(); S.pop_back();
                int j = S.back(); S.pop_back();
                int k = S.back(); S.pop_back();
                ans.push_back({3,i,j,k}), bkt[3ll*v].push_back(std::min({i,j,k}));
            }
        }

        printf("Yes\n");
        printf("%d\n",(int)ans.size());
        for (auto opt : ans)
            for (int i = 0; i < (int)opt.size(); i++)
                printf("%d%c",opt[i]," \n"[i==(int)opt.size()-1]);
    }
}

int main() {
    int T;
    scanf("%d",&T);
    while (T--) Solution :: Solve();
}