#include<bits/stdc++.h>

using namespace std;

#define int __int128

__int128 read() {
    __int128 x = 0, f = 1;
    char c = getchar();

    while (c < '0' || c > '9') {
        if (c == '-') f = -1;
        c = getchar();
    }
    // cout << (int)f << ;

    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getchar();
    }

    return f * x;
}

void write(__int128 x) {
    if (x < 0) x = -x, putchar('-');
    if (x >= 10) write(x / 10);
    putchar(x % 10 + '0');
}

struct note{
    int x,y;
    note operator - (const note &b) const{
        return {x - b.x,y - b.y};
    }
}p[4],q[4],col[4];

int xj(note a,note b) {return a.x * b.y - a.y * b.x;}
bool check(note a)
{
    return (a.x == 0 && a.y == 1) || (a.x == 0 && a.y == -1)
    || (a.x == 1 && a.y == -1) || (a.x == 1 && a.y == 0)
    || (a.x == -1 && a.y == 1) || (a.x == -1 && a.y == 0);
}

void solve()
{
    for(int i = 1;i <= 3;i++) p[i].x = read(),p[i].y = read();
    for(int i = 1;i <= 3;i++) q[i].x = read(),q[i].y = read();

    note a = p[2] - p[1],b = p[3] - p[1];
    int d = xj(a,b);

    for(int i = 1;i <= 3;i++)
    {
        note rr = q[i] - p[1];
        int u = xj(rr,b),v = xj(a,rr);
        if(u % d != 0 || v % d != 0) 
        {
            cout << "No\n";
            return;
        }

        col[i] = {u/d,v/d};

        int cc = (col[i].x - col[i].y) % 3;
        if((cc + 3) % 3 != i - 1) 
        {
            cout << "No\n";
            return;
        }
    }

    // cout <<"okokaaa";

    for(int i = 1;i <= 3;i++) for(int j = i+1;j <= 3;j++) if(!check(col[j] - col[i]))
    {
        cout << "No\n";
        return;
    }

    cout << "Yes\n";
    return;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);

    int t = read();
    while(t--) solve();
    return 0;
}