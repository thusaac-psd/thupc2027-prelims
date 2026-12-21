#include <iostream>
#include <vector>

using uint = unsigned int;
using ll = long long;
using ull = unsigned long long;

namespace solve {
void solve() {
    uint n;
    std::cin >> n;

    uint half = (n + 1) / 2;

    std::vector<std::pair<uint, uint>> rng(half);

    for (size_t i = 0; i < half; i++) {
        rng[i].first = i;
        rng[i].second = i + half;
    }

    std::cout << half << std::endl;
    for (size_t i = 0; i < half; i++) {
        std::cout << rng[i].first + 1 << " " << rng[i].second << "\n";
    }

    std::string s;
    std::cin >> s;

    uint pcnt = 0, rcnt = 0;

    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '0') {
            break;
        }
        pcnt++;
    }

    for (int i = s.size() - 1; i >= 0; i--) {
        if (s[i] == '0') {
            break;
        }
        rcnt++;
    }

    uint last = half * 2 - 1;

    if (!(pcnt + rcnt)) {
        std::cout << n << std::endl;
    }
    else if (pcnt) {
        std::cout << pcnt - 1 + 1 << std::endl;
    }
    else {
        std::cout << last - rcnt + 1 << std::endl;
    }
}
} // namespace solve

int main() {
    solve::solve();
    std::cout << std::flush;
}

/**
 * 好的我们来看看这个题目。
 *
 * 实际上就是要求覆盖每个点的区间集合互不相同。
 *
 * 不是啊我觉得答案就是 n 啊。
 *
 * 是吗。
 *
 * 是不是并非。
 *
 * 首先一次增加两个位置。那么答案是要大于等于 ceil((n - 1) / 2) 的。
 *
 * 看看 6 呢。
 *
 * 1 4 2 5 3 6 是几来着。
 *
 * 哦这是 5。
 *
 * 但是 8 的答案是 4。
 *
 * 哦，那是不是直接这样做就对了。
 *
 * 因为你肯定需要包含两个端点中的一个，因此答案肯定至少大于等于 ceil(n / 2)
 *
 * 另一方面，构造答案是容易的。
 *
 * 5 是 3 啊。
 *
 * 显然没办法 2。因为 2 ^ 2 = 4。看上去就全对了。
 */