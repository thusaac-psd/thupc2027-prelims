#include<bits/stdc++.h>
#define fo(x, y, z) for(register int (x) = (y); (x) <= (z); (x)++)
#define fu(x, y, z) for(register int (x) = (y); (x) >= (z); (x)--)
using namespace std;
typedef long long ll;
#define lx ll
inline lx qr()
{
	char ch = getchar();lx x = 0 , f = 1;
	for(;ch<'0'||ch>'9';ch = getchar()) if(ch == '-') f = -1;
	for(;ch>= '0' && ch<= '9';ch = getchar()) x = (x<<3) + (x<<1) + (ch^48);
	return x*f;
}
#undef lx
#define qr qr()
#define pii pair<int, int>
#define pil pair<int, ll>
#define fi first
#define se second
const int Ratio = 0;
const int N = 5e5 + 5;
const int mod = 1e9 + 7;
int n, m;
string s;
namespace Wisadel
{
    short main()
    {
        // freopen(".in", "r", stdin) , freopen(".out", "w", stdout);
        n = qr;
        m = (n + 1) / 2;
        cout << m << endl;
        fo(i, 1, m)
        {
            int l = i + 1, r = i + m;
            cout << l << ' ' << r << endl;
        }
        cin >> s;
        int cnt = 0;
        fo(i, 0, m - 1) if (s[i] == '1') cnt ++;
        if(!cnt) cout << 1 << endl;
        else if(s[0] == '1')
        {
            int ans = 0;
            fo(i, 0, m - 1) if(s[i] == '0')
            {
                ans = i;
                break;
            }
            cout << ans << endl;
        }
        else
        {
            int ans = 0;
            fo(i, 0, m - 1) if(s[i] == '1')
            {
                ans = i + 1 + m;
                break;
            }
            cout << ans << endl;
        }
        return Ratio;
    }
}
int main(){return Wisadel::main();}