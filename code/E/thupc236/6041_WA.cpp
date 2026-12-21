#include<bits/stdc++.h>
#define int long long
#define y1 qht_yjx
#define hash ZhaoAk
#define maxn 2000005
// #define endl "\n"
#define nullptr 0
#define rep(i ,a ,b) for (int i = a ;i <= b ;i ++)
#define per(i ,a ,b) for (int i = b ;i >= a ;i --)
#define vt vector
#define pb push_back
#define pii pair <int ,int>
#define I ios :: sync_with_stdio (nullptr);
#define AK cin.tie (nullptr);
#define CSP cout.tie (nullptr);


using namespace std;


string s;


signed main()
{
	I AK CSP

    int n;
    cin >> n;

    int m = ((n + 1) >> 1);

    cout << m << endl;
    rep (i ,1 ,m)
        cout << i << " " << (i + m - 1) << endl;

    cin >> s;
    s = "$" + s;
    
    vt <int> ps;
    rep (i ,1 ,m)
        if (s[i] == '1')
            ps.pb (i);

    if (! ps.size ())
        cout << n << endl;
    else if (ps.size () == m)
        cout << m << endl;
    else if (ps.back () == m)
        cout << ps[0] + m - 1 << endl;
    else
        cout << ps[0] << endl;
        
	return !!!!! ("ShZhao" && "SHzhao");
}
//Code by Lyyq.
//wage.


