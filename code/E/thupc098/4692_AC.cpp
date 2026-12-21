#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define pii pair<int, int>
const int N = 1e5 + 5;

int n, m, k, T, c;
vector<pii> ans;
int main(){
    // freopen(".in", "r", stdin);
    // freopen(".out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    cin >> n;
    if(n & 1) cout << n / 2 + 1 << '\n';
    else cout << n / 2 << '\n';
    cout.flush();

    if(n & 1) ans.push_back({n / 2 + 1, n / 2 + 1});
    int mid1 = n / 2, mid2 = (n & 1 ? mid1 + 2 : mid1 + 1);
    while(mid1 >= 2){
        ans.push_back({mid1, mid2});
        mid1--, mid2++;
    }

    if(n >= 2){
        int fen = (n & 1 ? n / 2 + 1 : n / 2);
        ans.push_back({1, fen});
    }
    
    for(auto i : ans){
        cout << i.first << " " << i.second << '\n';
        cout.flush();
    }

    string s;
    cin >> s;
    int len = s.size();
    
    for(int i = 0; i < s.size(); i++){
        int l = ans[i].first, r = ans[i].second;
        if(i == len - 1){
            if(s[i] == '1') cout << 1 << '\n', cout.flush();
            else cout << n << '\n', cout.flush();
            return 0;
        }
        if(s[i] == '1'){
            if(s[len - 1] == '1'){
                cout << l << '\n';
                cout.flush();
            }
            else{
                cout << r << '\n';
                cout.flush();
            }
            return 0;
        }
    }
    return 0;
}