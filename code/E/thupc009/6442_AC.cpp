#include <bits/stdc++.h>
using namespace std;
typedef pair <int, int> PII;
int n, L, R, pl, pr, cnt;
int ans;
string S;
vector <PII> q, now, nxt;
void solve (int l, int r)
{
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (!L) L = mid + 1;
    else R = mid;
    if (R) {
        q.push_back({L, R});
        L = R = 0;
    }
    nxt.push_back({l, mid});
    nxt.push_back({mid + 1, r});
}
void resolve (int l, int r)
{
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (!L) L = mid + 1;
    else R = mid;
    if (R) {
        int sp = S[cnt] - '0';
        if (!sp) {
            if (pr <= R) pr = min(pr, L - 1);
            if (pl >= L) pl = max(pl, R + 1);
        }
        else {
            pl = max(pl, L);
            pr = min(pr, R);
        }
        cnt++;
        L = R = 0;
        // printf("%d %d %d !\n", cnt, pl, pr);
    }
    nxt.push_back({l, mid});
    nxt.push_back({mid + 1, r});
}

int main ()
{
    scanf("%d", &n);
    nxt = vector<PII>();
    nxt.push_back({1, n});
    while (!nxt.empty()) {
        now = nxt;
        nxt.clear();
        for (auto &[l, r] : now) {
            // printf("%d %d !\n", l, r);
            solve(l, r);
        }
        if (L) {
            R = n;
            q.push_back({L, R});
            L = R = 0;
        }
    }

    printf("%lu\n", q.size());
    fflush(stdout);
    for (PII i : q) {
        printf("%d %d\n", i.first, i.second);
        fflush(stdout);
    }

    cin >> S;
    pl = 1;
    pr = n;
    nxt = vector<PII>();
    nxt.push_back({1, n});
    while (!nxt.empty()) {
        now = nxt;
        nxt.clear();
        for (auto &[l, r] : now) resolve(l, r);
        if (L) {
            R = n;
            int sp = S[cnt] - '0';
            if (!sp) {
                if (pr <= R) pr = min(pr, L - 1);
                if (pl >= L) pl = max(pl, R + 1);
            }
            else {
                pl = max(pl, L);
                pr = min(pr, R);
            }
            cnt++;
            L = R = 0;
            // printf("%d %d %d !\n", cnt, pl, pr);
        }
    }
    
    printf("%d\n", pl);
    fflush(stdout);
    return 0;
}