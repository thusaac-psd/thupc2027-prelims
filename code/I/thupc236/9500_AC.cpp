#include <bits/stdc++.h>
#define int long long
#define i128 __int128
#define y1 qht_yjx
#define hash ZhaoAk
#define maxn 2000005
#define endl "\n"
#define nullptr 0
#define rep(i, a, b) for (int i = a; i <= b; i++)
#define per(i, a, b) for (int i = b; i >= a; i--)
#define vt vector
#define pb push_back
#define pii pair<int, int>
#define I ios::sync_with_stdio(nullptr);
#define AK cin.tie(nullptr);
#define CSP cout.tie(nullptr);


using namespace std;


struct p
{
    int x ,y;
    friend p operator - (p &a ,p &b)
    {
        return {a.x - b.x, a.y - b.y};
    }
} ;


int trans[6][4] =
{
    {1 ,0 ,0 ,1} ,
    {- 1 ,1 ,0 ,1} ,
    {1 ,0 ,1 ,- 1} ,
    {- 1 ,1 ,- 1 ,0} ,
    {0 ,- 1 ,1 ,- 1} ,
    {0 ,- 1 ,- 1 ,0}
} ;

void Gogogo ()
{
    p P[4] ,Q[4];
    rep (i ,1 ,3)
        cin >> P[i].x >> P[i].y;
    rep (i ,1 ,3)
        cin >> Q[i].x >> Q[i].y;

    p u = P[2] - P[1];
    p v = P[3] - P[1];
    p uq = Q[2] - Q[1];
    p vq = Q[3] - Q[1];

    bool ok = 0;
    rep (k ,0 ,5)
    {
        int a1 = trans[k][0], b1 = trans[k][1];
        int a2 = trans[k][2], b2 = trans[k][3];
        p ut = {a1 * u.x + b1 * v.x ,a1 * u.y + b1 * v.y};
        p vt = {a2 * u.x + b2 * v.x ,a2 * u.y + b2 * v.y};
        if (ut.x == uq.x && ut.y == uq.y && vt.x == vq.x && vt.y == vq.y)
        {
            ok = 1;
            break ;
        }
    }
    if ( !ok)
    {
        cout << "No\n";
        return ;
    }

    p w = Q[1] - P[1];

    i128 D = (i128) uq.x * vq.y - (i128) uq.y * vq.x;
    i128 num_s = (i128) w.x * vq.y - (i128) w.y * vq.x;
    i128 num_t = (i128) uq.x * w.y - (i128) uq.y * w.x;

    if (num_s % D != 0 || num_t % D != 0)
    {
        cout << "No" << endl;
        return ;
    }

    i128 s = num_s / D;
    i128 t = num_t / D;
    i128 diff = s - t;

    if (diff % 3 != 0)
        cout << "No" << endl;
    else
        cout << "Yes" << endl;

    return ;
}


signed main()
{
    I AK CSP
    
    int T;
    cin >> T;
    
    while (T --)
        Gogogo ();
    
    return !!!!!("ShZhao" && "SHzhao");
}
// Code by Lyyq.
// wage.


