#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second

const int N = 2e5+10,LG2 = 60,LG3 = 38;

int n,m;
ll S,a[N];
int cnt[LG2][LG3],cnt3[LG2][LG3],cnt2[LG2][LG3];
vector<int> id[LG2][LG3];
int now[LG3];

void solve()
{
    cin >> n;
    S = 0;
    for(int i=1;i<=n;i++)
    {
        cin >> a[i];
        S += a[i];
    }
    for(int i=1;i<=n;i++)
    {
        if(S % a[i] != 0) {cout << "No\n";return;}
        ll now=S/a[i];
        int cnt2=0,cnt3=0;
        while(now%2 == 0) cnt2++,now/=2;
        while(now%3 == 0) cnt3++,now/=3;
        if(now != 1) {cout << "No\n";return;}
        cnt[cnt2][cnt3]++;
        id[cnt2][cnt3].push_back(i);
    }
    // cerr << "QAQ!\n";
    now[0] = 1;
    for(int i=0;i<LG2;i++)
    {
        for(int j=0;j<LG3;j++)
        {
            while(cnt[i][j])
            {
                // cerr << i << ' ' << j << "QAQ!\n";
                if(now[j]) {cnt[i][j]--,now[j]--;continue;}
                bool fl=1;
                for(int k=j-1;k>=0;k--)
                {
                    if(now[k])
                    {
                        // cerr << k << "QAQ!\n";
                        fl = 0;
                        now[k]--;
                        for(int l=k+1;l<j;l++) {now[l] += 2;cnt3[i][l]++;}
                        now[j]+=3,cnt3[i][j]++;
                        break;
                    }
                }
                if(fl) {cout << "No\n";return;}
            }
        }
        for(int j=0;j<LG3;j++)
        {
            cnt2[i+1][j] += now[j];
            now[j] *= 2;
        }
    }
    cout << "Yes\n";
    vector<vector<int>> ANS;
    for(int i=LG2-1;i>=0;i--)
    {
        for(int j=LG3-1;j>=0;j--)
        {
            // cerr << i << ' ' << j << ' ' << cnt2[i][j] << ',' << cnt3[i][j] << '\n';
            while(cnt3[i][j])
            {
                assert(id[i][j].size() >= 3);
                int a=id[i][j].back();id[i][j].pop_back();
                int b=id[i][j].back();id[i][j].pop_back();
                int c=id[i][j].back();id[i][j].pop_back();
                ANS.push_back({3,a,b,c}); // << ' ' << a << ' ' << b << ' ' << c << '\n';
                id[i][j-1].push_back(min({a,b,c}));
                cnt3[i][j]--;
            }
            while(cnt2[i][j])
            {
                assert(id[i][j].size() >= 2);
                int a=id[i][j].back();id[i][j].pop_back();
                int b=id[i][j].back();id[i][j].pop_back();
                // cout << 2 << ' ' << a << ' ' << b << '\n';
                ANS.push_back({2,a,b});
                id[i-1][j].push_back(min(a,b));
                cnt2[i][j]--;
            }
            if(i || j) assert(id[i][j].empty());
        }
    }
    assert(id[0][0].size() == 1);
    id[0][0].pop_back();
    cout << ANS.size() << '\n';
    for(auto X:ANS)
    {
        for(auto x:X) cout << x << ' ';
        cout << '\n';
    }
}
void init()
{
    memset(cnt,0,sizeof(cnt));
    memset(cnt2,0,sizeof(cnt2));
    memset(cnt3,0,sizeof(cnt3));
    memset(now,0,sizeof(now));
    for(int i=0;i<LG2;i++) for(int j=0;j<LG3;j++)
    {
        id[i][j].clear();
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    cin >> T;
    while(T--)
    {
        solve();
        init();
    }
}