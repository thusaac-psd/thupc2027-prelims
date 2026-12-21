// checker input contestant_output jury_answer
#include "testlib.h"
#include <algorithm>
#include <string>
#include <vector>

using namespace std;



bool readDecision(InStream& stream) {
    string label = stream.readToken();
    for(auto &it:label) it = toupper(it);
    if (label == "YES") return true;
    if (label == "NO") return false;
    stream.quitf(_wa, "expected YES or NO");
}

// A zero weight marks a retired ID. Clear a consumed ID immediately so
// selecting it twice in the same operation also fails.
void replay(InStream& stream, vector<long long> weight) {
    const int n = static_cast<int>(weight.size()) - 1;
    const int m = stream.readInt(n / 2, n - 1, "m");
    int alive = n;
    for (int step = 1; step <= m; ++step) {
        const int k = stream.readInt(2, 3, "k");
        int survivor = n + 1;
        long long unit = 0;
        for (int j = 0; j < k; ++j) {
            const int id = stream.readInt(1, n, "id");
            if (weight[id] == 0)
                stream.quitf(_wa, "step %d: ID %d is retired or repeated", step, id);
            if (j == 0) unit = weight[id];
            if (weight[id] != unit)
                stream.quitf(_wa, "step %d: unequal pile weights", step);
            survivor = min(survivor, id);
            weight[id] = 0;
        }
        weight[survivor] = unit * k;
        alive -= k - 1;
    }
    if (alive != 1)
        stream.quitf(_wa, "after %d operations, %d piles remain", m, alive);
}

int main(int argc, char** argv) {
    registerTestlibCmd(argc, argv);
    const long long limit = 1000000000000000000LL;
    const int t = inf.readInt(1, 10000, "T");
    int remainingN = 200000;
    for (int tc = 1; tc <= t; ++tc) {
        setTestCase(tc);
        const int n = inf.readInt(2, 200000, "n");
        remainingN -= n;
        ensuref(remainingN >= 0, "sum of n exceeds 200000");
        vector<long long> weight(n + 1);
        long long sum = 0;
        for (int i = 1; i <= n; ++i) {
            weight[i] = inf.readLong(1, limit, "a_i");
            sum += weight[i];
            ensuref(sum <= limit, "case sum exceeds 10^18");
        }

        const bool possible = readDecision(ans);
        // Frozen packs store only labels. Public samples and standard-solution
        // outputs can also have a certificate after YES, starting with m.
        if (possible && !ans.seekEof() && ans.curChar() != 'Y' && ans.curChar() != 'N')
            replay(ans, weight);

        const bool yes = readDecision(ouf);
        if (yes) {
            replay(ouf, weight);
            if (!possible)
                quitf(_fail, "valid contestant construction contradicts jury NO");
        } else if (possible) {
            quitf(_wa, "reported NO for a feasible case");
        }
    }
    ensuref(inf.seekEof() && ans.seekEof(), "extra data in input or jury answer");
    if (!ouf.seekEof()) quitf(_wa, "extra tokens after the last case");
    quitf(_ok, "all %d cases passed", t);
}
