#include <bits/extc++.h>

using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;

#ifndef YUAN_DEBUG
struct __X
{
    __X& operator<<(const auto& str) {return *this;}
    void sp([[maybe_unused]] const std::string& str = "") {}
} dout;
#define debug(x)
#endif

void solve()
{
    int n;
    std::cin >> n;

    std::vector<i64> arr(n);
    for (auto &x: arr)
    {
        std::cin >> x;
    }

    std::map<i64, std::priority_queue<int, std::vector<int>, std::greater<>>> mp;
    for (int i = 0; i < n; ++i)
    {
        mp[arr[i]].push(i + 1);
    }

    std::vector<std::vector<int>> ans;
    auto op = [&](int cnt, i64 ai, auto &pq) -> void
    {
        int first = pq.top();

        ans.push_back({});
        for (int i = 0; i < cnt; ++i)
        {
            ans.back().push_back(pq.top());
            pq.pop();
        }

        mp[cnt * ai].push(first);
    };

    while (!mp.empty())
    {
        auto ai = mp.begin()->first;
        auto pq = mp.begin()->second;

        if (mp.size() == 1 && pq.size() == 1)
        {
            break;
        }

        if (pq.size() < 2)
        {
            std::cout << "No\n";
            return;
        }

        if (pq.size() & 1)
        {
            op(3, ai, pq);
        }

        if (pq.empty())
        {
            mp.erase(ai);
            continue;
        }

        if ((mp.find(3 * ai) != mp.end()) && mp[3 * ai].size() < 2)
        {
            if (pq.size() < 6)
            {
                std::cout << "No\n";
                return;
            }

            op(3, ai, pq);
            op(3, ai, pq);
        }

        while (!pq.empty())
        {
            op(2, ai, pq);
        }

        mp.erase(ai);
    }

    std::cout << "Yes\n";

    std::cout << ans.size() << "\n";
    for (auto &line: ans)
    {
        std::cout << line.size();
        for (auto &x: line)
        {
            std::cout << " " << x;
        }
        std::cout << "\n";
    }
}

int main()
{
    std::cin.tie(nullptr)->sync_with_stdio(false);

    int t = 1;
    std::cin >> t;
    while (t--)
    {
        solve();
    }
}