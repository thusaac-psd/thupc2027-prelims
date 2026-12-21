#include<bits/stdc++.h>
#define int long long
#define y1 qht_yjx
#define hash ZhaoAk
#define maxn 2000005
#define endl "\n"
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


string s ,t;


int tong[27];


string get (string s)
{
    string s_ ,S;
    
    memset (tong ,0 ,sizeof tong);
    
    for (char ch : s)
    {
        tong[ch - 'a'] ++;
        if (s_.size () >= 2 && ch == s_[s_.size () - 2])
            swap (s_[s_.size () - 1] ,s_[s_.size () - 2]) ,s_.pop_back ();
        else
            s_.pb (ch);
    }
    
    for (char ch : s_)
        if (tong[ch - 'a' + 1] & 1)
            tong[ch - 'a' + 1] ++ ,S.pb (ch);
    
    return S;
}


int ts[27] ,tt[27];


int bs = 0x57f ,mod = 900000000000019;


void Gogogo ()
{
    cin >> s >> t;

    memset (ts ,0 ,sizeof ts);
    memset (tt ,0 ,sizeof tt);

    for (char ch : s)
        ts[ch - 'a' + 1] ^= 1;
    for (char ch : t)
        tt[ch - 'a' + 1] ^= 1;

    rep (i ,1 ,26)
        if (ts[i] != tt[i])
        {
            cout << 0;
            return ;
        }

    cout << 1;
    return ;

    int qwq = 0;
    rep (i ,0 ,25)
        qwq |= ts[i];

    if (! qwq)
    {
        if ((int) (s.size () == 0) ^ (int) (t.size () == 0))
        {
            cout << 0;
            return ;
        }
        else
        {
            cout << 1;
            return ;
        }
    }
    
    string s_ = get (s) ,t_ = get (t);

    t_ = t_ + t_;

    int hashs = 0 ,hasht = 0;
    int n = s_.size ();
    s_ = "$" + s_ ,t_ = "$" + t_;

    rep (i ,1 ,n)
        hashs = (hashs * bs + s_[i]) % mod ,hasht = (hasht * bs + t_[i]);
    int prod = 1;
    rep (i ,1 ,n - 1)
        prod = prod * bs % mod;

    if (hashs == hasht)
    {
        cout << 1;
        return ;
    }
    
    rep (i ,1 ,n)
    {
        hasht = ((hasht + mod - prod * t_[i] % mod) % mod * bs % mod + t_[i + n]) % mod;
        if (hashs == hasht)
        {
            cout << 1;
            return ;
        }
    }
    
    cout << 0;
    
    return ;
}


signed main()
{
	I AK CSP

    int T;
    cin >> T;

    while (T --)
        Gogogo ();
        
	return !!!!! ("ShZhao" && "SHzhao");
}
//Code by Lyyq.
//wage.


