#include<bits/stdc++.h>
using namespace std;
#define int long long
int t;
struct node{
    int x,y;
    node operator-(node a){
        return {x-a.x,y-a.y};
    }
    node operator+(node a){
        return {x+a.x,y+a.y};
    }
    node operator*(int k){
        return {x*k,y*k};
    }
    bool operator==(node a){
        return x==a.x&&y==a.y;
    }
};
double dis(node a,node b)
{
    return sqrtl((a.x-b.x)*(a.x-b.x)+(a.y-b.y)*(a.y-b.y));
}
node read()
{
    int x,y;
    cin>>x>>y;
    return (node){x,y};
}
node p(node i,node j,node k)
{
    return {(j.x+k.x-i.x),(j.y+k.y-i.y)};
}
bool solve(node a,node b,node c,node d,node e,node f)
{
    node ab=a-b,ac=a-c,ad=d-a;
    int k1,k2=(ab.x*ad.y-ab.y*ad.x)/(ab.x*ac.y-ac.x*ab.y);
    if(ab.x==0)k1=(ad.y-k2*ac.y)/ab.y;
    else k1=(ad.x-k2*ac.x)/ab.x;
    if(a+ab*k1+ac*k2==d);
    else return 0;
    int k=-k1+k2;
    k=(k%3+3)%3;
    if(k==1){
        swap(a,b);
        swap(b,c);
    }
    if(k==2){
        swap(a,c);
        swap(b,c);
    }
    a=a+ab*k1+ac*k2;
    b=b+ab*k1+ac*k2;
    c=c+ab*k1+ac*k2;
    return (a==d&&b==e&&c==f);
}
signed main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin>>t;
    while(t--)
    {
        node a=read(),
        b=read(),
        c=read(),
        d=read(),
        e=read(),
        f=read();
        if(solve(a,b,c,d,e,f)||solve(a,b,c,p(d,e,f),e,f)||solve(a,b,c,d,p(e,d,f),f)||solve(a,b,c,d,e,p(f,e,d)))
            cout<<"Yes\n";
        else cout<<"No\n";
    }
    return 0;
}