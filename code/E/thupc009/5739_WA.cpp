#include <cstdio>
#include <vector>
using namespace std;
typedef pair <int, int> PII;
int n;
int ans;
vector <PII> q;
void solve (int l, int r, int i, int j)
{
    if (r - l <= 1) return;
    int lmid = (l + i - 1) >> 1, rmid = r + j >> 1;
    q.emplace_back(lmid + 1, rmid);
    solve(l, i, lmid, lmid + 1), solve(j, r, rmid, rmid + 1);
}
void resolve (int l, int r, int i, int j, int b)
{
    if (r - l <= 1)
    {
        if (~b) ans = b ? r : l;
        return;
    }
    int lmid = (l + i - 1) >> 1, rmid = r + j >> 1;
    int t;
    scanf("%1d", &t);
    resolve(l, i, lmid, lmid + 1, !b ? t : -1), resolve(j, r, rmid, rmid + 1, b == 1 ? !t : -1);
}
int main ()
{
    scanf("%d", &n);
    int mid = 1 + n >> 1;
    q.emplace_back(mid + 1, n);
    solve(1, n, mid, mid + 1);

    printf("%lu\n", q.size());
    fflush(stdout);
    for (PII i : q) {
        printf("%d %d\n", i.first, i.second);
        fflush(stdout);
    }

    int t;
    scanf("%1d", &t);
    resolve(1, n, mid, mid + 1, t);
    printf("%d\n", ans);
    fflush(stdout);
    
    return 0;
}