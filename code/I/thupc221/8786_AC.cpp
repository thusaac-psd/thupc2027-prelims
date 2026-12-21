#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ld=long long;

struct node
{
    ld x,y;
    inline friend node operator - (node x, node y)
    {
        node res;
        res.x = x.x - y.x;
        res.y = x.y - y.y;
        return res;
    }
    inline friend bool operator == (node x, node y)
    {
        return x.x==y.x&&x.y==y.y;
    }
    void display()
    {
        cout << x << ' ' << y << '\n';
    }
};

void solve()
{
    node n1,n2,n3;cin >> n1.x >> n1.y >> n2.x >> n2.y >> n3.x >> n3.y;
    node u1,u2,u3;cin >> u1.x >> u1.y >> u2.x >> u2.y >> u3.x >> u3.y;
    n2=n2-n3;n1=n1-n3;
    u1=u1-n3;u2=u2-n3;u3=u3-n3;
    n3=n3-n3;
    ld x1=n1.x,x2=n2.x,y1=n1.y,y2=n2.y;

    // u1.display();u2.display();u3.display();

    auto to=[&](node n,node &res)->bool
    {
        __int128 mu=((__int128)x1*y2-(__int128)x2*y1);
        __int128 uzi=(__int128)n.x*y2-(__int128)x2*n.y;
        __int128 vzi=(__int128)x1*n.y-(__int128)n.x*y1;
        if(uzi%mu!=0||vzi%mu!=0) return 0;
        res.x=(ll)(uzi/mu);
        res.y=(ll)(vzi/mu);
        return 1;
    };

    // to((node){-1,-1}).display();
    node c3;
    // c3.display();
    if(!to(u3,c3)) {cout << "No\n";return;};

    u1=u1-u3;u2=u2-u3;u3=u3-u3;
    if(!to(u1,u1)||!to(u2,u2)) {cout << "No\n";return;};
    // u1.display();u2.display();u3.display();
    node r3;
    function<bool(node,node)> ck=[&](node a,node b)
    {
        if(a==(node){1,0})
        {
            if(b==(node){0,1}||b==(node){1,-1}) {r3={0,0};return 1;}
            else return 0;
        }
        if(a==(node){-1,1})
        {
            if(b==(node){-1,0}||b==(node){0,1}) {r3={0,0};return 1;}
            else return 0;
        }
        if(a==(node){0,-1})
        {

            if(b==(node){-1,0}) {r3={0,0};return 1;}
            if(b==(node){1,-1}) {r3={0,0};return 1;}
            else return 0;
        }
        return 0;
    };
    if(ck(u1,u2)&&((c3.x-r3.x)-(c3.y-r3.y))%3==0)
    {
        cout << "Yes\n";
    }
    else 
    {
        cout << "No\n";
    }

}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t=1;cin >> t;
    while(t--) solve();
}