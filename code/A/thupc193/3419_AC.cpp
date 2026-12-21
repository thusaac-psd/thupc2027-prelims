#include <bits/stdc++.h>
using namespace std;
using i128 = __int128; 
using ull = unsigned long long; 
using ll = long long;
#define int long long 
#define eb emplace_back
#define lb lower_bound
#define ub upper_bound
#define fi first
#define se second
#define ls (u << 1)
#define rs ((u << 1) + 1)
#define all(x) x.begin(),x.end()
#define size(x) (int)(x).size()
#define FOR(i,s,n) for(int i = s;i <= n;++i)
#define RFOR(i,s,n) for(int i = n;i >= s;--i)
#define debug(x) cout << #x << " = " << x << '\n'
using pi = pair<int, int>;
using vi = vector<int>;
using vvi = vector<vi>;
using vpi = vector<pi>;
using vvpi = vector<vpi>;
// mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
template <typename T> using min_heap = priority_queue<T,vector<T>,greater<T>>;//小根堆
template <typename T> using max_heap = priority_queue<T>;//大根堆
template <typename T> constexpr T lowbit(T x) { return x & -x; }
template <typename T> constexpr T abs(T num) { return num < 0 ? -num : num; }
template <typename T> constexpr T gcd(T a,T b) { a = abs(a),b = abs(b); return b ? gcd(b, a % b) : a; }
template <typename T> constexpr T lcm(T a,T b) { return a / gcd(a, b) * b; }
template <typename T> constexpr T ceil(T a,T b) { return (a + b - 1) / b; }
const int dir[4][2] = {{1,0},{0,1},{-1,0},{0,-1}};
const double EPS = 1e-8;
const int Maxn = 2e5+5;
const int mod = 998244353;
const int inf = 1e18;
const int is_multi_case = 1;



void solve(){
	string s1,s2;
    cin >> s1 >> s2;
    vi a(30),b(30);
    for(auto x : s1){
        // cout << x << '\n';
        a[x-'a']++;
        // cout << x-'a'<<"fff'\n";
    }
    for(auto x : s2){
        b[x-'a']++;
    }   
    FOR(i,0,25){
        // cout << abs(a[i]-b[i]) << '\n';
        if(abs(a[i]-b[i])%2 == 1){
            cout << 0;
            return;
        }
    }
    cout << 1;
}

signed main(){
	ios::sync_with_stdio(false),cin.tie(0);
	if(is_multi_case){
		int T; cin >> T;
		while(T--){
			solve();
		}		
	}else{
		solve();
	}
	return 0;
}
/*
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡀⣀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣤⣾⣿⣿⣿⣿⣿⣿⣿⣿⣿⣶⣦⣀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣴⣿⣿⣿⣿⣿⣿⠏⠀⠀⠀⢻⣿⣿⣿⣿⣿⣿⣶⣀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣿⣿⣿⣿⣿⣿⣿⣿⠀⠀⠀⠀⠀⣿⠋⠀⠈⢿⡏⠀⢿⣿⣦⡀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣠⠿⣿⣟⣿⠿⠭⣉⠬⣦⣀⠀⠀⢀⠁⠀⠀⠀⢸⠀⠀⣸⣿⣿⣿⣷⣄
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⠶⣚⠭⠖⠚⠉⠀⠀⠀⠀⢠⠋⠀⠀⠀⠀⠉⠛⠀⠀⠀⠉⠙⠻⡀⠞⠙⢿⣿⣿⣿⣿⣿⡄
⠀⠀⣀⣤⣄⡀⠀⠀⠀⠱⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣈⠀⠀⠀⣀⡞⠀⠀⠀⠈⣄⠀⠀⠀⠷⣄⠀⠀⣿⣿⣿⣿⣿⣿
⢀⠟⠀⠀⠀⢈⢷⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠛⠉⠀⡁⠀⠀⠀⢀⠇⠓⠲⠒⠉⢸⣿⣿⣿⣿⣿⣿⣿⣿
⠋⠀⠀⠀⣠⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠛⢤⣠⠠⠛⠀⠀⠀⠙⠦⢿⣿⣿⣿⣿⣿⣿⣿⠁
⠀⠀⠀⣰⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢲⠀⠀⠀⠀⣆⠀⠀⠀⠀⠀⠀⢻⣿⣿⣿⣿⣿⣿
⠀⠀⣰⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇⣆⠀⢀⣾⣿⣶⠂⠀⠀⠀⠀⠐⢿⣿⣿⣿⣿⣿⡄
⠀⢀⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⢿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠁⠠⣿⢟⣿⠉⠀⣾⣩⠖⠤⡀⠀⠀⠙⣿⣿⣿⣿⣿⣦
⠀⡾⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡟⡟⠀⠀⠀⠀⠀⠀⠀⡾⠀⠀⢸⠀⠀⠀⠙⣟⠀⣠⣿⠃⠀⠀⠀⠀⠀⠀⠀⢿⣿⣿⣿⣿⣷
⠁⠃⠀⠀⠀⠀⠀⠀⠀⠀⢀⣿⠀⡇⠀⠀⠀⠀⠀⠀⠀⡇⠀⠀⣾⠀⠀⠀⠀⠀⠙⢿⣿⠀⡇⠀⠀⠀⠀⠀⠀⠀⢿⣿⣟⡏⠉
⢸⠀⠀⠀⠀⠀⠀⠀⣀⠖⣿⠁⠀⠁⠀⠀⠀⠀⠀⠀⠀⣿⠀⠀⣿⠀⠤⠤⠀⠀⠀⠀⠀⠉⣇⠀⠀⠀⠀⠀⠀⠀⠈⡀⠀⢸
⠘⠀⠀⠀⠀⠀⠀⠞⠀⣸⠃⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⡇⢦⠀⣟⣿⣿⣿⣿⣿⣿⣿⣷⣤⡇⠀⠀⠀⠀⠀⠀⠀⠀⡇⡀⢸
⠉⡥⣂⡜⠀⠀⠀⠀⠀⣯⠀⠀⠀⢉⠤⠀⠉⠉⠉⠀⠀⠀⠀⠀⠀⠛⠛⠛⠉⠉⠉⠁⠉⡾⠁⠀⠀⣄⣀⠀⠀⠀⣠⢳⣿⢸
⠴⠚⠀⠁⠀⠀⠀⠀⠀⢻⠀⢀⣴⣿⣿⣿⣿⠛⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣴⠛⣀⣤⠞⠋⣠⠋⠀⣀⠖⠀⢸⠸⣸
⠀⠀⢸⠀⠀⠀⠀⠀⠀⠈⣷⣿⣿⡿⠛⠉⠀⠀⠀⠀⠒⡟⠀⠛⡄⠀⠀⠀⠀⠀⠈⠉⠉⠀⢀⣀⡿⠶⠟⢫⠠⡀⠀⢸⠀⠉
⠀⠀⣸⢀⣿⠀⠀⠀⠀⠀⢿⡏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⣄⠀⣸⠀⠀⠀⠀⠀⢀⣠⣾⠟⠁⠀⠀⣤⡀⢸⠀⠙⢦⡜⡀
⠀⠀⣿⣾⡌⣇⠀⠀⠀⠀⠀⠿⣦⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣶⣿⣿⣷⣦⣀⠀⢀⡟⠀⢻⡿
⠀⠀⠸⣿⠀⣹⠷⣤⣤⡤⠀⠀⠀⠉⣿⠛⠛⠛⠓⠒⠚⣛⣶⣄⣀⣀⣴⣿⣿⣿⣿⣿⢡⣿⣯⡋⠀⢠⠤⣄
⠀⠀⠿⠖⠋⠀⠀⢀⠇⠀⠀⠀⠀⢀⣿⣠⠖⣃⣀⣠⣿⡜⣿⣿⣿⢛⣿⠟⠛⠛⢿⣯⣿⡛⠻⠿⢷⣘⠀⠀⢻⠀⠀⠀⠀⣤⣀
⠀⠀⠀⠀⠀⠀⡤⠋⠀⠀⠀⠀⠒⠉⢉⠞⠁⠀⠀⠹⣿⣇⣿⠛⡗⢹⠀⠀⠀⠀⠀⠹⣿⠹⣦⠀⠀⠀⠻⣄⣰⣀⣀⠀⠀⠸⠀⠉⠷⡀
⣤⣤⠤⠒⠋⠁⠀⠀⠀⡤⣄⠖⠀⣠⠻⠀⠀⠀⠀⣾⣿⠟⠀⢀⣇⡨⠉⠁⠀⠀⠀⢀⣿⡇⣿⡀⠀⠀⠀⠈⣎⠀⠀⠹⠀⠀⡇⠀⠀⠙
⠀⠀⠈⠉⠛⠒⠒⠒⠛⢏⢻⢠⠃⠸⡀⠀⠐⣠⠏⣿⢋⣄⢠⠁⢀⣿⡱⠈⠀⠉⣛⣿⣿⢣⣿⠀⠀⠀⠀⠀⠸⠶⣤⡴⠀⢠⠃
⠀⠀⠀⠀⠀⠀⣠⠖⠦⣈⠊⠇⠀⠀⣿⣶⣬⣤⣿⠁⡯⠀⠉⠀⢸⣿⣷⠙⠖⠋⢰⠉⠉⠀⠀⠀⠀⠀⠀⠀⠀⡗⠃⠀⠀⡟
⠀⠀⠀⠀⠀⠀⢧⣀⡀⠀⢸⠀⠀⠀⠈⠛⠛⠋⠀⠀⣷⡈⠦⠤⣿⣿⣿⡤⠤⠖⠹⡀⠀⠀⠀⠀⠀⠀⠀⠀⠴⡇⠀⢀⡞
⠀⠀⠀⠀⠀⠀⠀⠀⠀⡃⢸⠀⠀⠀⠀⠀⠀⠀⠀⣶⣿⢟⠋⢰⣿⣿⣿⣿⡏⣿⠁⠀⠉⠀⠀⠀⠀⠀⠀⠀⣰⣤⠴⠋
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠓⠚⣧⠀⠀⠀⠀⠀⠀⣾⣿⣮⣾⣶⣿⣿⣿⣿⣿⣿⣾⠉⠊⠀⣶⣧⣤⣀⣠⣴⣿⣿

*/