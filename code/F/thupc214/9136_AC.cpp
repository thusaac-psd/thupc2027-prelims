#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define pii std::pair<int,int>
#define vint std::vector<int>
#define vpair std::vector<pii>
#define eb emplace_back
#define all(x) (x).begin(),(x).end()
#define SZ(x) (x).size()
#define debug(...) fprintf(stderr,##__VA_ARGS__)

template<typename T>
void read(T &x){
    x=0;
    int f=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-') f=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9') x=x*10+(int)(c-'0'),c=getchar();
    x*=f;
}

std::stack<char>st;
template<typename T>
void print(T x){
    if(x==0) putchar('0');
    if(x<0) putchar('-'),x=-x;
    while(st.size()) st.pop();
    while(x) st.push((char)('0'+x%10)),x/=10;
    while(st.size()) putchar(st.top()),st.pop();
}

template<typename T>
void printsp(T x){
    print(x),putchar(' ');
}

template<typename T>
void println(T x){
    print(x),putchar('\n');
}

template<typename T,typename I>
bool chkmin(T &a,I b){
    if(a>b) return a=b,1;
    return 0;
}

template<typename T,typename I>
bool chkmax(T &a,I b){
    if(a<b) return a=b,1;
    return 0;
}

template<typename T,typename I>
void addedge(std::vector<I>*vec,T u,T v){
    vec[u].push_back(v);
}

template<typename T,typename I,typename K>
void addedge(std::vector<K>*vec,T u,T v,I w){
    vec[u].push_back({v,w});
}

template<typename T,typename I>
void addd(std::vector<I>*vec,T u,T v){
    addedge(vec,u,v),addedge(vec,v,u);
}

template<typename T,typename I,typename K>
void addd(std::vector<K>*vec,T u,T v,I w){
    addedge(vec,u,v,w),addedge(vec,v,u,w);
}

bool Mbe;

const int inf=1e18,MOD1=998244353,MOD2=1e9+7;

const int maxn=2e5+10,lim=1e18;

int T,n,a[maxn],gd,sum,b[60][60],c[60][60];
std::map<int,pii>mp;
std::vector<std::array<int,3>>ops;
vint idx[60][60];

bool Men;

signed main(){
    debug("%.6lfMB\n",(&Mbe-&Men)/1048576.0);
    int mul=1;
    for(int i=0;i<60;i++){
        int m=mul;
        for(int j=0;m<=lim;j++){
            mp[m]={i,j};
            m*=3;
        }
        mul*=2;
    }
    read(T);
    while(T--){
        read(n);
        ops.clear();
        gd=sum=0;
        for(int i=0;i<60;i++)for(int j=0;j<60;j++)b[i][j]=c[i][j]=0;
        for(int i=1;i<=n;i++)read(a[i]),gd=std::__gcd(gd,a[i]);
        bool fl=1;
        for(int i=1;i<=n;i++){
            a[i]/=gd;
            sum+=a[i];
            if(!mp.count(a[i])){fl=0;break;}
            b[mp[a[i]].fi][mp[a[i]].se]++;
        }
        if(!mp.count(sum))fl=0;
        if(!fl){
            printf("No\n");
            continue;
        }
        // debug("ok\n");
        c[mp[sum].fi][mp[sum].se]=1;
        // for(int i=0;i<59;i++)for(int j=0;j<59;j++)if(b[i][j])debug("i=%lld j=%lld b=%lld\n",i,j,b[i][j]);
        for(int j=59;(~j)&&fl;j--){
            for(int i=0;i<60&&fl;i++){
                while(b[i][j]){
                    // debug("i=%lld j=%lld b=%lld\n",i,j,b[i][j]);
                    bool d=0;
                    for(int k=i;k<60;k++){
                        if(c[k][j]){
                            d=1;
                            // debug("k=%lld j=%lld c=%lld\n",k,j,c[k][j]);
                            if(k==i){
                                c[k][j]--,b[i][j]--;
                                break;
                            }
                            c[k][j]--;
                            for(int p=k-1;p>=i;p--)c[p][j]++,ops.push_back({p,j,2});
                            b[i][j]--;
                            break;
                        }
                    }
                    if(!d){fl=0;break;}
                }
            }
            if(!j)break;
            for(int i=0;i<60;i++)if(c[i][j]){
                c[i][j-1]+=3*c[i][j];
                // c[i][j]=0;
                for(int k=1;k<=c[i][j];k++)ops.push_back({i,j-1,3});
                c[i][j]=0;
                // debug("i=%lld j-1=%lld\n",i,j-1);
            }
        }
        for(int i=0;i<60&&fl;i++)for(int j=0;j<60;j++)if(c[i][j])fl=0,assert(0);//,debug("%lld %lld\n",i,j);
        if(!fl)printf("No\n");
        else{
            std::reverse(all(ops));
            printf("Yes\n");
            println(SZ(ops));
            for(int i=0;i<60;i++)for(int j=0;j<60;j++)idx[i][j].clear();
            for(int i=1;i<=n;i++)idx[mp[a[i]].fi][mp[a[i]].se].eb(i);
            for(auto[i,j,k]:ops){
                // debug("i=%lld j=%lld k=%lld\n",i,j,k);
                if(k==2){
                    int x=idx[i][j].back(),y;
                    idx[i][j].pop_back();
                    y=idx[i][j].back();
                    idx[i][j].pop_back();
                    idx[i+1][j].eb(std::min(x,y));
                    printf("2 %lld %lld\n",x,y);
                }else{
                    int x=idx[i][j].back(),y,z;
                    idx[i][j].pop_back();
                    y=idx[i][j].back();
                    idx[i][j].pop_back();
                    z=idx[i][j].back();
                    idx[i][j].pop_back();
                    idx[i][j+1].eb(std::min(x,std::min(y,z)));
                    printf("3 %lld %lld %lld\n",x,y,z);
                }
            }
        }
    }
    debug("%.6lfms\n",1e3*clock()/CLOCKS_PER_SEC);
}