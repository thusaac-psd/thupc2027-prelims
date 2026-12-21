/*
以下内容至第31行为缺省源，赛前生成
*/
#include <bits/stdc++.h>
#define int long long
#define N 1145140
#define lowbit(x) ((x)&(-x))
#define elif else if
#define lb u<<1
#define rb u<<1|1
const int inf=0x66ccff66ccff;
const int mod=998244353;
void gx(int &x,int y){
    x=std::max(x,y);
}
int read(){
    int f=1,s=0;char c=getchar();
    while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
    while(c>='0'&&c<='9'){s=(s<<1)+(s<<3)+(c-'0');c=getchar();}
    return f*s;
}
int ksm(int a,int b,int c){
    int ans=1;
    while(b){
        if(b&1)ans=(1ll*ans*a)%c;
        a=(1ll*a*a)%c;
        b>>=1;
    }
    return ans;
}

int n,a[N],m;
#define pii std::pair<int,int>
std::vector<pii> qu;
std::string s;

void solve1(){
    for(int i=1;i+2<=n;i+=2){
        qu.push_back({i,i+2});
    }
    qu.push_back({2,n-2});
    m=qu.size();
    printf("%lld\n",qu.size());
    fflush(stdout);
    for(auto [l,r]:qu){
        printf("%lld %lld\n",l,r);
        fflush(stdout);
    }
    std::cin>>s;
    for(int i=0;i<m;++i){
        if(s[i]=='1'){
            a[qu[i].first]++;
            a[qu[i].second+1]--;
        }
    }
    if(s[m-1]=='0'){
        int pos;pos=0;
        for(int i=1;i<=n;++i){
            a[i]+=a[i-1];
        }
        if(a[1])printf("1");
        elif(a[n-1])printf("%lld",n-1);
        else printf("%lld",n);
    }else{
        int pos;pos=0;
        for(int i=1;i<=n;++i){
            a[i]+=a[i-1];
            if(a[i]>a[pos]||(a[i]==a[pos]&&(i%2==0)))pos=i;
        }
        printf("%lld",pos);
    }
    fflush(stdout);
}

void solve2(){
    for(int i=1;i+2<=n;i+=2){
        qu.push_back({i,i+2});
    }
    qu.push_back({2,n-1});
    m=qu.size();
    printf("%lld\n",qu.size());
    fflush(stdout);
    for(auto [l,r]:qu){
        printf("%lld %lld\n",l,r);
        fflush(stdout);
    }
    std::cin>>s;
    for(int i=0;i<m;++i){
        if(s[i]=='1'){
            a[qu[i].first]++;
            a[qu[i].second+1]--;
        }
    }
    if(s[m-1]=='0'){
        int pos;pos=0;
        for(int i=1;i<=n;++i){
            a[i]+=a[i-1];
        }
        if(a[1])printf("1");
        else printf("%lld",n);
    }else{
        int pos;pos=0;
        for(int i=1;i<=n;++i){
            a[i]+=a[i-1];
            if(a[i]>a[pos]||(a[i]==a[pos]&&(i%2==0)))pos=i;
        }
        printf("%lld",pos);
    }
    fflush(stdout);
}

signed main(){
    n=read();
    if(n==2){
        printf("1\n");
        fflush(stdout);
        printf("1 1\n");
        fflush(stdout);
        std::cin>>s;
        if(s=="1")printf("1");
        else printf("2");
        fflush(stdout);
    }elif(n==3){
        printf("2\n");
        fflush(stdout);
        printf("1 2\n");
        fflush(stdout);
        printf("2 3\n");
        fflush(stdout);
        std::cin>>s;
        if(s=="11")printf("2");
        elif(s=="10")printf("1");
        else printf("3");
        fflush(stdout);
    }elif(n==4){
        printf("2\n");
        fflush(stdout);
        printf("1 2\n");
        fflush(stdout);
        printf("2 3\n");
        fflush(stdout);
        std::cin>>s;
        if(s=="11")printf("2");
        elif(s=="10")printf("1");
        elif(s=="00")printf("4");
        else printf("3");
        fflush(stdout);
    }
    elif(n%2==0){
        solve1();
    }else{
        solve2();
    }
    
    return 0;
}