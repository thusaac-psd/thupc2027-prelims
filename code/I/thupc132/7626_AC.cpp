#include<bits/stdc++.h>
using namespace std;
__int128 sx[4],sy[4],tx[4],ty[4];
__int128 gcd(__int128 x,__int128 y)
{
    return y==0?x:gcd(y,x%y);
}
__int128 Exgcd(__int128 a, __int128 b, __int128 &x, __int128 &y) {
  if (!b) {
    x = 1;
    y = 0;
    return a;
  }
  __int128 d = Exgcd(b, a % b, x, y);
  __int128 t = x;
  x = y;
  y = t - (a / b) * y;
  return d;
}
#define p(x) cout<<(long long)(x)<<' ';
bool solve(int s1,int s2,int s3,int t1,int t2,int t3)
{
    if(!(sx[s2]-sx[s1]==tx[t2]-tx[t1] && sx[s3]-sx[s2]==tx[t3]-tx[t2] &&
         sy[s2]-sy[s1]==ty[t2]-ty[t1] && sy[s3]-sy[s2]==ty[t3]-ty[t2]) &&
       !(sx[s2]-sx[s1]==tx[t3]-tx[t2] && sx[s3]-sx[s2]==tx[t2]-tx[t1] &&
         sy[s2]-sy[s1]==ty[t3]-ty[t2] && sy[s3]-sy[s2]==ty[t2]-ty[t1]))
            return 0;
    __int128 xdel=tx[t1]-sx[s1],ydel=ty[t1]-sy[s1];
    __int128 ox1=sx[s2]-sx[s1],oy1=sy[s2]-sy[s1];
    __int128 ox2=sx[s3]-sx[s2],oy2=sy[s3]-sy[s2];
    //cout<<xdel<<' '<<ydel<<' '<<ox1<<' '<<oy1<<' '<<ox2<<' '<<oy2<<'\n';
    //a*ox1+b*ox2=xdel
    //a*oy1+b*oy2=ydel
    //a*ox1*oy1+b*ox2*oy1=xdel*oy1
    //a*ox1*oy1+b*oy2*ox1=ydel*ox1
    __int128 a,b;
    __int128 vert=0;
    if(ox2*oy1!=oy2*ox1)
    {
        b=(ydel*ox1-xdel*oy1)/(oy2*ox1-ox2*oy1);
        if(ox1!=0)
            a=(xdel-b*ox2)/ox1;
        else
            a=(ydel-b*oy2)/oy1;
        //p(xdel)p(ydel)p(ox1)p(ox2)p(oy1)p(oy2)p(a)p(b)cout<<'\n';
        if(a*ox1+b*ox2!=xdel || a*oy1+b*oy2!=ydel)
            return 0;
        vert=((a+b)%3+3)%3;
        //p(vert);cout<<'\n';
    }
    else if(xdel*oy1!=ydel*ox1)
        return 0;
    else
    {
        __int128 basex=gcd(ox1,ox2),basey=gcd(oy1,oy2);
        if(xdel!=0 && basex==0 || ydel!=0 && basey==0)
            return 0;
        if(basex!=0 && xdel%basex!=0 || basey!=0 && ydel%basey!=0)
            return 0;
        __int128 step1=(basex!=0?(ox1/basex):(basey!=0?(oy1/basey):(vert=-1,0)));
        __int128 step2=(basex!=0?(ox2/basex):(basey!=0?(oy2/basey):(vert=-1,0)));
        Exgcd(step1,step2,a,b);
        //cout<<step1<<' '<<step2<<' '<<a<<' '<<b<<'\n';
        a*=(basex!=0?(xdel/basex):(basey!=0?(ydel/basey):(vert=-1,0)));
        b*=(basex!=0?(xdel/basex):(basey!=0?(ydel/basey):(vert=-1,0)));
        if(vert==0)
            vert=((a+b)%3+3)%3;
        if((step1-step2)%3!=0)
            vert=-1;
    }
    if(vert==-1)
        return 1;
    if(vert==0 && t1==s1)
        return 1;
    if(vert==1 && t3==s1)
        return 1;
    if(vert==2 && t2==s1)
        return 1;
    return 0;
}
int main()
{
    //freopen("2.in","r",stdin);
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--)
    {
        for(int i=1;i<=3;i++)
        {
            long long g1,g2;
            cin>>g1>>g2;
            sx[i]=g1,sy[i]=g2;
        }
        for(int i=1;i<=3;i++)
        {
            long long g1,g2;
            cin>>g1>>g2;
            tx[i]=g1,ty[i]=g2;
        }
        bool flag=0;
        if(solve(1,2,3,1,2,3))
            flag=1;
        else if(solve(1,2,3,2,3,1))
            flag=1;
        else if(solve(1,2,3,3,1,2))
            flag=1;
        cout<<(flag?"Yes\n":"No\n");
    }
    return 0;
}
