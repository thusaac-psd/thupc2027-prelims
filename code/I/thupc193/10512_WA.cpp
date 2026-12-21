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
	int x1[3],y1[3];
    int x2[3],y2[3];
    FOR(i,0,2){
        cin >> x1[i] >> y1[i];
    }
    FOR(i,0,2){
        cin >> x2[i] >> y2[i];
    }

    // int xx[3][3],yy[3][3];
    vi fk1,fk2;
    FOR(i,0,2){
        FOR(j,i+1,2){
            // if(j == i) continue;
            // xx[i][j] = abs(x1[i]-x1[j]);
            // yy[i][j] = abs(y1[i]-y1[j]);
            int dis1 = (x1[i]-x1[j]) * (x1[i]-x1[j]) + (y1[i]-y1[j]) * (y1[i]-y1[j]);
            int dis2 = (x2[i]-x2[j]) * (x2[i]-x2[j]) + (y2[i]-y2[j]) * (y2[i]-y2[j]);
            // if(dis1 != dis2){
            //     cout << i << ' ' << j << '\n';
            //     cout << dis1 << ' ' << dis2 << '\n';
            //     cout << "No" << '\n';
            //     return;
            // }
            fk1.eb(dis1);
            fk2.eb(dis2);
        }
    }
    sort(all(fk1));
    sort(all(fk2));
    if(fk1 != fk2){
        cout << "No" << '\n';
        return;
    }

    FOR(i,0,2){
        int dx1,dx2,dy1,dy2;
        dx1 = x1[(i+1)%3] + x1[(i+2)%3] - x1[i] - x1[i];
        dx2 = 2*x1[(i+1)%3] - x1[(i+2)%3] - x1[i];
        dy1 = y1[(i+1)%3] + y1[(i+2)%3] - y1[i] - y1[i];
        dy2 = 2*y1[(i+1)%3] - y1[(i+2)%3] - y1[i];        

        int a,b;
        int t1,t2;
        t1 = (x2[i] - x1[i])*dy1 - (y2[i] - y1[i])*dx1;
        t2 = dy1*dx2 - dy2*dx1;

        // if(t2 == 0){
        //     if(dx1 != 0){
        //         t1 = (x2[i] - x1[i]) * dy1;
        //         t2 = (y2[i] - y1[i]) * dx1;
        //     }else{
        //         t1 = (x2[i] - x1[i]) * dy2;
        //         t2 = (y2[i] - y1[i]) * dx2;
        //     }
        //     if(t1 % t2 != 0){
        //         cout << "No" << '\n';
        //         return;                
        //     }else{
        //         continue;
        //     }
        // }

        if((t1 % t2 != 0)){
            cout << "No" << '\n';
            return;
        }
        b = t1/t2;

        if(dx1 != 0){
            t1 = (x2[i] - x1[i]) - b*dx2;
            t2 = dx1;
        }else{
            t1 = (y2[i] - y1[i]) - b*dy2;
            t2 = dy1;           
        }

        if((t1 % t2 != 0)){
            cout << "No" << '\n';
            return;            
        }
        // a = t1/t2;
    }
    cout << "Yes" << '\n';


    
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