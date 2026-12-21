#include<bits/stdc++.h>
#define int long long
#define i128 __int128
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


struct p
{
    int x ,y;

    friend p operator + (p a ,p b)
    {
        return {a.x + b.x ,a.y + b.y};
    }

    friend p operator - (p a ,p b)
    {
        return {a.x - b.x ,a.y - b.y};
    }

    friend p operator * (p a ,int b)
    {
        return {a.x * b ,a.y * b};
    }
} ;


struct st
{
    p ppp[4];
    
    friend bool operator < (st tt ,st o)
    {
        rep (i ,0 ,3)
        {
            if (tt.ppp[i].x != o.ppp[i].x)
                return tt.ppp[i].x < o.ppp[i].x;
            if (tt.ppp[i].y != o.ppp[i].y)
                return tt.ppp[i].y < o.ppp[i].y;
        }
        return false;
    }
} ;


st getnxt (const st &state ,int i)
{
   
    int j = i % 3 + 1;
    int k = (i + 1) % 3 + 1;

    st nxt = state;

    nxt.ppp[i].x = - state.ppp[i].x;
    nxt.ppp[i].y = - state.ppp[i].y;

    nxt.ppp[j].x = - state.ppp[k].x;
    nxt.ppp[j].y = - state.ppp[k].y;

    nxt.ppp[k].x = - state.ppp[j].x;
    nxt.ppp[k].y = - state.ppp[j].y;

    return nxt;
}


bool qaq (p w ,p v1 ,p v2)
{
    i128 det = (i128) v1.x * v2.y - (i128) v2.x * v1.y;

    if (det)
    {
        i128 numm = (i128) w.x * v2.y - (i128) w.y * v2.x;
        i128 numn = (i128) w.y * v1.x - (i128) w.x * v1.y;
        return (numm % det == 0) && (numn % det == 0);
    }

    if (! (v1.x | v1.y | v2.x | v2.y))
        return (w.x == 0) && (w.y == 0);

    if ((v1.x == 0) && (v1.y == 0))
        swap (v1 ,v2);

    i128 crm = (i128) v1.x * w.y - (i128) v1.y * w.x;
    if (crm)
        return 0;

    int idx = (int) (v1.x != 0);
    int a = idx ? v1.x : v1.y;
    int c = idx ? v2.x : v2.y;
    int e = idx ? w.x  : w.y;

    int hcf = __gcd (llabs (a) ,llabs (c));

    if (hcf == 0)
        return (e == 0);

    return e % hcf == 0;
}


p P[4] ,Q[4] ,r[4] ,s[4];


void Gogogo ()
{
    rep (i ,1 ,3)
        cin >> P[i].x >> P[i].y;

    rep (i ,1 ,3)
        cin >> Q[i].x >> Q[i].y;

    p sump = {0 ,0} ,sumq = {0 ,0};

    rep (i ,1 ,3)
        sump = sump + P[i] ,sumq = sumq + Q[i];

    rep (i ,1 ,3)
        r[i] = P[i] * 3 - sump ,s[i] = Q[i] * 3 - sumq;

   st start = {{{0 ,0} ,r[1] ,r[2] ,r[3] }};
    st tar   = {{{0 ,0} ,s[1] ,s[2] ,s[3] }};

    map <st ,pii> dst;
    queue <st> q;

    dst[start] = {0 ,0};
    q.push (start);

    while (! q.empty ())
    {
        st cur = q.front ();
        q.pop ();

        pii d = dst[cur];

        rep (i ,1 ,3)
        {
            st nxt = getnxt (cur ,i);

            if (! dst.count (nxt))
            {
                pii dd = {d.first  - cur.ppp[i].x ,d.second - cur.ppp[i].y};
                dst[nxt] = dd;
                q.push (nxt);
            }
        }
    }

    if (! dst.count (tar))
    {
        cout << "No\n";
        return ;
    }

    p w = {sumq.x - sump.x - dst[tar].first ,sumq.y - sump.y - dst[tar].second};

    p v1 = (r[1] - r[2]) * 3;
    p v2 = (r[2] - r[3]) * 3;

    cout << (qaq (w ,v1 ,v2) ? "Yes" : "No") << '\n';
}

signed main()
{
    I AK CSP

    int T;
    cin >> T;

    while (T --)
        Gogogo ();

    return 0;
}
// Code by Lyyq.
// wage.


