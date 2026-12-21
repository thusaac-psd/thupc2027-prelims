#include<bits/stdc++.h>
#define int long long
#define i128 __int128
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


int gcdd (int a ,int b)
{
    a = llabs (a);
    b = llabs (b);
    return __gcd (a ,b);
}


int exgcd (int a ,int b ,int &x ,int &y)
{
    if (b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }
    int x1 ,y1;
    int g = exgcd (b ,a % b ,x1 ,y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}


int inv (int a ,int mod)
{
    if (mod == 1) return 0;
    int x ,y;
    exgcd (a ,mod ,x ,y);
    x %= mod;
    if (x < 0) x += mod;
    return x;
}


struct L
{
    int type;
    p u;
    int A ,B ,C;
} ;

i128 abs128 (i128 x)
{
    return x < 0 ? -x : x;
}


i128 gcd128 (i128 a ,i128 b)
{
    a = abs128 (a);
    b = abs128 (b);
    while (b)
    {
        i128 t = a % b;
        a = b;
        b = t;
    }
    return a;
}

L getL (vt<p> v)
{
    L res;
    vt<p> vv;
    for (auto x : v)
        if (x.x || x.y)
            vv.pb (x);

    if (vv.empty ())
    {
        res.type = 0;
        return res;
    }

    int c = 0;
    for (auto x : vv)
        c = gcdd (c ,x.y);

    if (c == 0)
    {
        int d = 0;
        for (auto x : vv)
            d = gcdd (d ,x.x);

        if (d == 0)
            res.type = 0;
        else
        {
            res.type = 1;
            res.u = {d ,0};
        }
        return res;
    }

    i128 D = 0;
    int n = vv.size ();
    rep (i ,0 ,n - 1)
        rep (j ,i + 1 ,n - 1)
        {
            i128 det = (i128) vv[i].x * vv[j].y - (i128) vv[i].y * vv[j].x;
            D = gcd128 (D ,det);
        }

    if (D == 0)
    {
        p v0;
        bool flag = false;
        for (auto x : vv)
            if (x.x || x.y)
            {
                v0 = x;
                flag = true;
                break;
            }

        if (!flag)
        {
            res.type = 0;
            return res;
        }

        int g0 = gcdd (v0.x ,v0.y);
        p d = {v0.x / g0 ,v0.y / g0};
        int g = 0;

        for (auto x : vv)
        {
            int k;
            if (d.x != 0) k = x.x / d.x;
            else k = x.y / d.y;
            g = gcdd (g ,k);
        }

        res.type = 1;
        res.u = {g * d.x ,g * d.y};
        return res;
    }

    int A = (int) (D / c);
    int b_res = 0 ,mod = 1;

    for (auto x : vv)
    {
        int yp = x.y / c;
        int Acoef = yp * mod;
        int Bcoef = x.x - yp * b_res;
        int g = gcdd (Acoef ,A);
        int mod1 = A / g;
        int t0;

        if (mod1 == 1)
            t0 = 0;
        else
        {
            int A1 = (Acoef / g) % mod1;
            if (A1 < 0) A1 += mod1;

            int B1 = (Bcoef / g) % mod1;
            if (B1 < 0) B1 += mod1;

            int invA = inv (A1 ,mod1);
            t0 = ( (i128) B1 * invA ) % mod1;
        }

        int new_mod = mod * mod1;
        int new_b = b_res + mod * t0;
        new_b %= new_mod;
        if (new_b < 0) new_b += new_mod;

        b_res = new_b;
        mod = new_mod;
    }

    int B = b_res % A;
    if (B < 0) B += A;

    res.type = 2;
    res.A = A;
    res.B = B;
    res.C = c;

    return res;
}


bool inL (p w ,L l)
{
    if (l.type == 0)
        return w.x == 0 && w.y == 0;

    if (l.type == 1)
    {
        p u = l.u;

        if ((i128) w.x * u.y != (i128) w.y * u.x)
            return false;

        if (u.x != 0)
        {
            if (w.x % u.x != 0)
                return false;
            int k = w.x / u.x;
            return w.y == k * u.y;
        }
        else if (u.y != 0)
        {
            if (w.y % u.y != 0)
                return false;
            int k = w.y / u.y;
            return w.x == k * u.x;
        }
        else
            return w.x == 0 && w.y == 0;
    }

    if (w.y % l.C != 0)
        return false;

    int n = w.y / l.C;
    int rem = w.x - n * l.B;
    return rem % l.A == 0;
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

    st start = {{{0 ,0} ,r[1] ,r[2] ,r[3] }} ,tar = {{{0 ,0} ,s[1] ,s[2] ,s[3] }};

    map <st ,p> dst;
    queue <st> q;

    dst[start] = {0 ,0};
    q.push (start);

    while (! q.empty ())
    {
        st cur = q.front ();
        q.pop ();

        p d = dst[cur];

        rep (i ,1 ,3)
        {
            st nxt = getnxt (cur ,i);

            if (! dst.count (nxt))
            {
                p dd = {d.x - cur.ppp[i].x ,d.y - cur.ppp[i].y};
                dst[nxt] = dd;
                q.push (nxt);
            }
        }
    }

    vt<p> cyc;

    for (auto &it : dst)
    {
        st cur = it.first;
        p d = it.second;

        rep (i ,1 ,3)
        {
            st nxt = getnxt (cur ,i);
            p dd = {d.x - cur.ppp[i].x ,d.y - cur.ppp[i].y};

            if (dst.count (nxt))
            {
                p nd = dst[nxt];
                p c = {dd.x - nd.x ,dd.y - nd.y};
                if (c.x || c.y)
                    cyc.pb (c);
            }
        }
    }

    L l = getL (cyc);

    if (! dst.count (tar))
    {
        cout << "No" << endl;
        return ;
    }

    p D_t = dst[tar];
    p w = {sumq.x - sump.x - D_t.x ,sumq.y - sump.y - D_t.y};

    cout << (inL (w ,l) ? "Yes" : "No") << endl;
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


