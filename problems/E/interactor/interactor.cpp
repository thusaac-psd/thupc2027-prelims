// Usage: interactor CASE.in RUN.out [CASE.ans [REPORT]]
// CASE.in holds n and p (n first, then p; whitespace-separated); CASE.ans is unused.
// RUN.out is a writable output file. Connect stdin/stdout to the contestant.
#include "testlib.h"
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

// For i < j, all intervals covering j also cover i exactly when
// i >= max(left endpoint at j). Equal coverage counts then imply equal signatures.
pair<int, int> findCollision(int n, int m, const vector<int> &diff,
                             const vector<int> &rightmost)
{
    vector<int> last(m + 1), active;
    int count = 0;
    for (int j = 1; j <= n; ++j)
    {
        count += diff[j];
        if (rightmost[j])
            active.push_back(j);
        while (!active.empty() && rightmost[active.back()] < j)
            active.pop_back();
        int left = active.empty() ? 1 : active.back();
        if (last[count] >= left)
            return {last[count], j};
        last[count] = j;
    }
    return {0, 0};
}

int main(int argc, char **argv)
{
    registerInteraction(argc, argv);

    const int n = inf.readInt(2, 100000, "n");
    int target = inf.readInt(1, n, "p");
    ensuref(inf.seekEof(), "extra data in judge input");

    cout << n << endl;
    const int m = ouf.readInt(1, (n + 1) / 2, "m");
    vector<pair<int, int>> intervals(m);
    vector<int> diff(n + 2), rightmost(n + 1);
    for (auto &interval : intervals)
    {
        const int l = ouf.readInt(1, n, "l");
        const int r = ouf.readInt(1, n, "r");
        if (l > r)
            quitf(_wa, "invalid interval [%d, %d]: l > r", l, r);
        interval = {l, r};
        ++diff[l];
        --diff[r + 1];
        rightmost[l] = max(rightmost[l], r);
    }

    const auto collision = findCollision(n, m, diff, rightmost);
    if (collision.first)
        target = collision.first;
    for (const auto &interval : intervals)
        cout.put(interval.first <= target && target <= interval.second ? '1' : '0');
    cout << endl;

    const int guess = ouf.readInt(1, n, "guess");
    tout << guess << endl;
    if (collision.first && guess == target)
        target = collision.second;
    if (guess != target)
        quitf(_wa, "guessed %d, position %d is consistent with the reply", guess, target);
    if (!ouf.seekEof())
        quitf(_wa, "extra output after answer");
    quitf(_ok, "found position %d using %d intervals", guess, m);
}
