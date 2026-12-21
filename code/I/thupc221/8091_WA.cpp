#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ld=long double;

const ll inf=1e9;

const ld eps=1e-9;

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
        return fabs(x.x-y.x)<=eps&&fabs(x.y-y.y)<=eps;
    }
    void display()
    {
        cout << x << ' ' << y << '\n';
    }
    bool ck()
    {
        return fabs(x-floor(x))<=eps&&fabs(y-floor(y))<=eps;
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

    auto to=[&](node n)->node
    {
        ld u=(n.x*y2-x2*n.y)/(x1*y2-x2*y1);
        ld v=(x1*n.y-n.x*y1)/(x1*y2-x2*y1);
        return {u,v};
    };

    // to((node){-1,-1}).display();
    node c3=to(u3);
    // c3.display();
    if(c3.ck()&&(ll)(c3.x-c3.y)%3==0) ;
    else {cout << "No\n";return ;}
    u1=u1-u3;u2=u2-u3;u3=u3-u3;
    u1=to(u1);u2=to(u2);
    // u1.display();u2.display();u3.display();
    function<bool(node,node)> ck=[&](node a,node b)
    {
        if(a==(node){1,0})
        {
            if(b==(node){0,1}||b==(node){1,-1}) return 1;
            else return 0;
        }
        if(a==(node){-1,1})
        {
            if(b==(node){-1,0}||b==(node){0,1}) return 1;
            else return 0;
        }
        if(a==(node){0,-1})
        {
            if(b==(node){-1,0}||b==(node){1,-1}) return 1;
            else return 0;
        }
        return 0;
    };
    if(ck(u1,u2))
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