#include<bits/stdc++.h>
using namespace std;
namespace BRUTE{

int s[300005],n;

#define gc getchar
#define fi first
#define mk make_pair
#define se second
void solve(int n){
    // n=read();
    // cin>>n;

    queue<int>q;
    q.push(0);vector<int>d(1<<n,-1);d[0]=0;
    vector<pair<int,int> >pre(1<<n);
    auto to=[&](int x,int i){
        int c=((x>>i)&1);int y=x;
        y^=(1<<i);
        for(int j=i-1;j>=0;j--)if(((x>>j)&1)==c){y^=(1<<j);break;}
        for(int j=i+1;j<n;j++)if(((x>>j)&1)==c){y^=(1<<j);break;}
        return y;
    };
    while(q.size()){
        int x=q.front();q.pop();
        for(int i=0;i<n;i++){
            int c=((x>>i)&1);int y=x;
            y^=(1<<i);
            for(int j=i-1;j>=0;j--)if(((x>>j)&1)==c){y^=(1<<j);break;}
            for(int j=i+1;j<n;j++)if(((x>>j)&1)==c){y^=(1<<j);break;}
            if(d[y]!=-1)continue;
            d[y]=d[x]+1,q.push(y),pre[y]=mk(x,i);
        }
    }

    // int mxd=0;
    // for(int s=0;s<(1<<n);s++)cmax(mxd,d[s]);
    // cerr<<"mxd = "<<mxd<<endl;
    // for(int s=0;s<(1<<n);s++)if(d[s]>=mxd){
    //     cout<<n<<endl;
    //     // cout<<"s = ";
    //     for(int i=0;i<n;i++)cout<<((s>>i)&1);puts("");
    // }

    for(int i=1;i<=n;i++){
        char c=gc();
        while(c!='0'&&c!='1')c=gc();
        if(c=='0')s[i]=0;
        else s[i]=1;
    }
    int T=0;
    for(int i=0;i<n;i++)if(s[i+1])T|=(1<<i);

    if(d[T]==-1)puts("-1");
    else{
        cout<<d[T]<<endl;
        vector<int>ans;
        while(T)ans.emplace_back(pre[T].se),T=pre[T].fi;
        // ans.emplace_back(2),ans.emplace_back(3);
        reverse(ans.begin(),ans.end());
        for(int x:ans)cout<<x+1<<" ";puts("");
        // int now=0;
        // for(int x:ans){
        //     now=to(now,x);
        //     for(int i=0;i<n;i++)cout<<(((now)>>i)&1);puts("");
        // }
    }
}

}
long long a,T,d[1000001],q,w,e,b,cnt,fa[1000001],si[1000001],an[1000001];
struct p{long long q,w;};
char s[1000001];

bool ch(bool sw)
{
    cnt=0;
    int bg=1,fl=1;
    bg=0;
    for(int i=1;i<=a-2;i++)
    {
        if(d[i]==d[i+1]&&d[i]==d[i+2])
        {
            bg=i;break;
        }
    }
    if(d[1]==1&&d[2]==1&&d[3]==0&&!bg)
    {
        an[++cnt]=1;
        d[1]=d[2]=0;
        bg=1;
    }
    if(d[1]==0&&d[2]==0&&d[3]==1&&!bg)
    {
        an[++cnt]=1;
        d[1]=d[2]=1;
        bg=1;
    }
    if(d[a]==1&&d[a-1]==1&&d[a-2]==0&&!bg)
    {
        an[++cnt]=a;
        d[a]=d[a-1]=0;
        bg=a-2;
    }
    if(d[a]==0&&d[a-1]==0&&d[a-2]==1&&!bg)
    {
        an[++cnt]=a;
        d[a]=d[a-1]=1;
        bg=a-2;
    }
    if(!bg) return 0;
    if(d[bg]==1) an[++cnt]=bg+1,d[bg]=d[bg+1]=d[bg+2]=0;
    int L=bg,R=bg+2;
    while(1)
    {
        while(L>1&&d[L-1]==0)
        {
            --L;
        }
        while(R<a&&d[R+1]==0)
        {
            ++R;
        }
        if(L>=4)
        {
            if(d[L-1]==1&&d[L-2]==1&&d[L-3]==1)
            {
                an[++cnt]=L-2;
                d[L-1]=d[L-2]=d[L-3]=0;
            }
            else if(d[L-1]==1&&d[L-2]==1)
            {
                an[++cnt]=R-1;
                d[L]=d[R]=d[R-1]=1;
                an[++cnt]=L-1;
                d[L]=d[L-1]=d[L-2]=0;
                R-=2;L-=2;
            }
            else if(d[L-1]==1)
            {   
                if(R==a)
                {
                    an[++cnt]=L+1;
                    d[L]=d[L+1]=1;
                    an[++cnt]=L;
                    d[L-1]=d[L]=d[L+1]=0;
                }
                else{
                an[++cnt]=L+1;
                d[L]=d[L+1]=d[R]=1;
                an[++cnt]=L;
                d[L]=d[L-1]=d[L+1]=0;
                R--;L--;
                }
            }
        }
        else if(L==3)
        {
            if(d[1]==1&&d[2]==1)
            {
                an[++cnt]=1;
                d[1]=d[2]=0;
            }
            else
            {
                if(R==a)
                {
                    an[++cnt]=L+1;
                    d[L]=d[L+1]=1;
                    an[++cnt]=L;
                    d[L-1]=d[L]=d[L+1]=0;
                }
                else{
                an[++cnt]=L+1;
                d[L]=d[L+1]=d[R]=1;
                an[++cnt]=L;
                d[L]=d[L-1]=d[L+1]=0;
                R--;L--;
                }
            }
        }
        else if(L==2)
        {
            if(R==a)
            {
                an[++cnt]=3;
                d[2]=d[3]=1;
                an[++cnt]=2;
                d[1]=d[2]=d[3]=0;
                continue;
            }
            an[++cnt]=L+1;
            d[L]=d[L+1]=d[R]=1;
            an[++cnt]=L;
            d[L]=d[L-1]=d[L+1]=0;
            R--,L--;
        }
        else
        {
            if(R==a) break;
            if(R<=a-3)
            {
                if(d[R+1]==1&&d[R+2]==1&&d[R+3]==1)
                {
                    an[++cnt]=R+2;
                    d[R+1]=d[R+2]=d[R+3]=0;
                }
                else if(d[R+1]==1&&d[R+2]==1)
                {
                    an[++cnt]=2;
                    d[1]=d[2]=d[R]=1;
                    an[++cnt]=R+1;
                    d[R]=d[R+1]=d[R+2]=0;
                    an[++cnt]=1;
                    d[1]=d[2]=0;
                }
                else if(d[R+1]==1)
                {
                    an[++cnt]=R-1;
                    d[R-1]=d[R]=1;
                    an[++cnt]=R;
                    d[R-1]=d[R]=d[R+1]=0;
                }
            }
            else if(R==a-2)
            {
                if(d[R+1]==1&&d[R+2]==1)
                {
                    an[++cnt]=a;
                    d[a-1]=d[a]=0;
                }
                else if(d[R+1]==1)
                {
                    an[++cnt]=R-1;
                    d[R-1]=d[R]=1;
                    an[++cnt]=R;
                    d[R-1]=d[R]=d[R+1]=0;
                }
            }
            else if(R==a-1)
            {
                an[++cnt]=R-1;
                d[R-1]=d[R]=1;
                an[++cnt]=R;
                d[R-1]=d[R]=d[R+1]=0;
            }
        }
    }
    if(fl&&cnt<=a-1)
    {
        printf("%lld\n",cnt);
        if(sw){
        for(int i=cnt;i>=1;i--) printf("%lld ",a-an[i]+1);
        }
        else{
            
        for(int i=cnt;i>=1;i--) printf("%lld ",an[i]);
        }
        printf("\n");
    }
    return fl;
}
int main()
{
    scanf("%lld",&T);
    for(int ii=1;ii<=T;ii++)
    {
        scanf("%lld",&a);
        // if(a<=10){BRUTE::solve(a);continue;}
        scanf("%s",s+1);
        for(int i=1;i<=a;i++)
        {
            d[i]=s[i]-'0';
        }
        if(ch(0))
        {
            continue;
        }
        for(int i=1;i<=a/2;i++) swap(d[i],d[a-i+1]);
        if(ch(1))
        {
            continue;
        }
        printf("-1\n");
    }
    return 0;
}