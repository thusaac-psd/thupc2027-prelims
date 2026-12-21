#include <bits/stdc++.h>

#define int long long
#define up(i ,x ,y) for(int i = x ; i <= y ; i ++)
#define dn(i ,x ,y) for(int i = x ; i >= y ; i --)
#define inf 2e18
#define lowbit(x) (x & -x)
#define PII pair <int ,int>
#define fir first
#define sec second
#define Mp make_pair
#define cin std :: cin
#define cout std :: cout
#define endl std :: endl

using namespace std;

inline int read() {int x = 0 ; char c = getchar() ; bool w = 0;while(c < '0' || c > '9') {	w |= (c == '-') ,c = getchar();} while(c >= '0' && c <= '9') {x = (x << 1) + (x << 3) + (c ^ 48) ,c = getchar();} return w ? -x : x;} 
inline void write(int x) {if(x < 0) x = -x ,putchar('-') ; if(x > 9) write(x / 10);putchar(x % 10 | 48);}
inline void writesp(int x) {write(x) ,putchar(' ');}
inline void writeln(int x) {write(x) ,putchar('\n');}

const int N = 5e5 + 10;
int n ,lim ,cnt0 ,cnt ,a[N] ,b[N] ,lft[N] ,rgt[N] ;
bool can[N] ; 

// inline bool check() {
//     bool flag = 1 ;
//     up(_ ,1 ,n) {
//         up(i ,1 ,n) can[i] = 1 ;
//         up(i ,1 ,lim) if(_ < a[i] || _ > b[i]) {
//             up(j ,a[i] ,b[i]) can[j] = 0 ; 
//         } else {
//             up(j ,1 ,a[i] - 1) can[j] = 0;
//             up(j ,b[i] + 1 ,n) can[j] = 0 ;
//         }
//         bool fl = 1 ; int cnt = 0 ;
//         up(i ,1 ,n) if(can[i]) ++ cnt ;
//         if(cnt > 1 || cnt == 0) fl = 0 ;
//         flag &= fl;
//         // cout << "now turn is : " << _ << endl;
//         // up(i ,1 ,4) cout << a[i] << ' ' << b[i] << endl;
//         // up(i ,1 ,8) cout << can[i] << endl;
//         // cout << "end --- " << endl;
//         if(!flag) return 0 ;
//     } return 1;
// }
// inline void dfs(int x) {
//     if(x == lim + 1) {
//             // up(i ,1 ,4) cout << a[i] << ' ' << b[i] << endl;
//         // puts("---") ; 
//         if(check()) {
//             up(i ,1 ,lim) cout << a[i] << ' ' << b[i] << endl;
//             puts("---") ;
//             exit(0) ;
//         } return ; 
//     }
//     up(i ,1 ,n) up(j ,i ,n) {
//         a[x] = i ,b[x] = j ; 
//         dfs(x + 1);
//         a[x] = b[x] = 0 ;
//     }
// }
namespace lolcrying {

	signed main(){

        // n = 10 ,lim = 5; 
        // dfs(1);
        cin >> n ; 
        if(n == 2) {
            cout << 1 << endl;
            cout << "1 1" << endl;
            string s ; cin >> s;
            if(s == "1") cout << 1 << endl;
            else cout << 2 << endl;
            return 0 ;
        }
        cout << (n + 1) / 2 << endl;
        cout << "1 2" << endl;
        lft[++ cnt] = 1 ,rgt[cnt] = 2;
        int i ;
        for(i = 2 ; i + 2 < n ; i += 2) lft[++ cnt] = i ,rgt[cnt] = i + 2 ,cout << i << ' ' << i + 2 << endl;
        cout << i << ' ' << i + 1 << endl;
        lft[++ cnt] = i ,rgt[cnt] = i + 1;

        string s ; cin >> s;

        int len = s.size() ,pl ,pr; s = ' ' + s;
        up(i ,1 ,len) {
            cnt0 += (s[i] == '0') ;
            if(s[i] == '1') up(j ,lft[i] ,rgt[i]) can[j] = 1 ,pl = lft[i] ,pr = rgt[i];
        }
        if(cnt0 == len) {
            cout << n << endl;
            return 0 ;
        }
        
        up(i ,1 ,len) {
            if(s[i] == '0') {
                if(rgt[i] >= pl || lft[i] <= pr) up(j ,lft[i] ,rgt[i]) can[j] = 0 ;
            } else if(s[i] == '1') {
                // cout << lft[i] << ' ' << rgt[i] << endl;
                if(lft[i] <= pr && rgt[i] > pr) {
                    cout << lft[i] << endl ; return 0 ;
                }
                if(rgt[i] >= pl && lft[i] < pl) {
                    cout << rgt[i] << endl ; return 0 ;
                }
            }
        }

        up(i ,1 ,n) {
            if(can[i]) { cout << i << endl ; return 0 ;}
        }
        return 0 ; 
	}
} signed main(){

//	freopen(".in" ,"r" ,stdin);
//	freopen(".out" ,"w" ,stdout);
	
	int T = 1;
	// int T = read();
	
	while(T --) lolcrying :: main();
	
	return 0 ; 
	
}