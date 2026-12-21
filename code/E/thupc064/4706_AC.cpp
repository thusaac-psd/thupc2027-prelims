#include<ctime>
#include<cstdio>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<vector>
typedef long long ll;
using namespace std;

const int N = 5e5, inf = 0x7fffffff >> 1;

int n;

vector<pair<int, int> > ask;
int tree[(N << 2) + 10];
void build(int u, int L, int R){
    if(L == R)
        return;
    int mid = (L + R) >> 1;
    build(u << 1, L, mid), build(u << 1 | 1, mid + 1, R);
    ask.push_back({L, mid}), tree[u] = ask.size();
}

char s[N + 10];

void solve(int u, int L, int R){
    if(L == R)
        return cout << L << '\n' << flush, void();
    int mid = (L + R) >> 1;
    if(s[tree[u]] == '1')
        solve(u << 1, L, mid);
    else
        solve(u << 1 | 1, mid + 1, R);
}

int main(){
    cin >> n;
    for(int l = 1, r = n >> 1; r < n; l++, r++)
        ask.push_back({l, r});
    int m = ask.size();
    cout << m << '\n' << flush;
    for(pair<int, int> i : ask)
        cout << i.first << ' ' << i.second << '\n' << flush;
    for(int i = 1; i <= m; i++)
        cin >> s[i];
    if(s[1] == '0' && s[m] == '0')
        cout << n << '\n' << flush;
    else if(s[1] == '1' && s[m] == '1')
        cout << ((n + 1) >> 1) << '\n' << flush;
    else if(s[1] == '0' && s[m] == '1'){
        for(int i = 1; i <= m; i++){
            if(s[i] == '1'){
                cout << ask[i - 1].second << '\n' << flush;
                break;
            }
        }
    }
    else{
        for(int i = 1; i <= m; i++){
            if(s[i] == '0'){
                cout << ask[i - 1].first - 1 << '\n' << flush;
                break;
            }
        }
    }
    return 0;
}
/*
g++ -o furina furina.cpp -std=c++14 -Wall -O2 -lm -Wl,--stack=2000000000 & furina
*/