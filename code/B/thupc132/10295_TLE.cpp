#include <bits/extc++.h>
using namespace std;

#define ull unsigned long long
const int N=1.5e5+5,M=3e7+1.5e5+5;
string s[N];
/*struct DSU{
    int f[M],n,siz[M];
    void init(){for(int i=1;i<=n;i++) f[i]=i,siz[i]=1;}
    int find(int x){if (x==f[x]) return x;else return f[x]=find(f[x]);}
    void merge(int u,int v){
        int x=find(u),y=find(v);
        if (x!=y){
            if (siz[x]>siz[y]){
                f[y]=x,siz[x]+=siz[y];
            }
            else f[x]=y,siz[y]+=siz[x];
        }
    }
}dsu;*/
int n,cnt,r[M],c[M];unordered_map<ull,int>mp;
int rcnt,tot,rans,sizp[M],rcntp;
struct node{
    int u,v,nxt;
}p[M];
int hed[N];
struct rtp{
    int x,nxt;
}rt[M];
int hdt[M];
void radd(int x,int y){
    rt[y].nxt=hdt[x];
    hdt[x]=y;
}
int lst1[M],lst2[M];
void add(int x,int y){
    if (x>n){
        c[x]++;
        if (c[x]==1&&r[x]){
            //rans++;
            for(int i=hdt[x];i;i=rt[i].nxt){
                if (rt[i].x==y){lst1[x]=y;continue;}
            //    dsu.merge(rt[i].x,x);
                c[rt[i].x]++;
                if (c[rt[i].x]==1&&r[rt[i].x]) rcnt++;
            }
            if (sizp[x]==1&&lst1[x]){
                lst2[x]=y;
                return;
            }
            r[y]++;
            if (c[y]&&r[y]==1) rcnt++;
            //dsu.merge(y,x);
        }
        else if (c[x]&&r[x]){
            //dsu.merge(y,x);
            r[y]++;
            if (c[y]&&r[y]==1) rcnt++;
            if (lst2[x]) {
            //    dsu.merge(lst2[x],x);
                c[lst2[x]]++;
                if (r[lst2[x]]&&c[lst2[x]]==1) rcnt++;
                lst2[x]=0;
            }
        }
        else{
            rcntp++;rt[rcntp].x=y;radd(x,rcntp);sizp[x]++;
        }
    }
    else{
        r[y]++;
        if (r[y]==1&&c[y]){
            //rans++;
            for(int i=hdt[y];i;i=rt[i].nxt){
                if (rt[i].x==x){lst2[y]=x;continue;}
            //    dsu.merge(rt[i].x,y);
                r[rt[i].x]++;
                if (r[rt[i].x]==1&&c[rt[i].x]) rcnt++;
            }
            if (sizp[y]==1&&lst2[y]){
                lst1[y]=x;
                return;
            }
            c[x]++;if (c[x]==1&&r[x]) rcnt++;
            //dsu.merge(y,x);
        }
        else if (c[y]&&r[y]){
            //dsu.merge(x,y);
            c[x]++;
            if (c[x]==1&&r[x]) rcnt++;
            if (lst1[y]){
            //    dsu.merge(lst1[y],y);
                r[lst1[y]]++;
                if (r[lst1[y]]==1&&c[lst1[y]]) rcnt++;
                lst1[y]=0;
            }
        }
        else{
            rcntp++;rt[rcntp].x=x;radd(y,rcntp);sizp[y]++;
        }
    }
}
void adt(int x,int y){
    p[y].nxt=hed[x];hed[x]=y;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>s[i];
    cnt=n;rans=n;int mx=0;
    for(int i=1;i<=n;i++){
        //cout<<i<<endl;
        ull hsh=1,now=0;int ansp=0;
        for(int j=0;j<s[i].length();j++){
            now=now*27+s[i][j]-'a'+1;
            if (!mp[now^1145141919810]) mp[now^1145141919810]=++cnt;
            ansp++;
            tot++;p[tot].u=mp[now^1145141919810];p[tot].v=i;
            adt(ansp,tot);
            mx=max(mx,ansp);
        //    cout<<mp[now]<<" "<<i<<endl;
        }
        now=0;ansp=0;
        for(int j=s[i].length()-1;j>=0;j--){
            now=now+(s[i][j]-'a'+1)*hsh;
            hsh*=27;
            if (!mp[now^1145141919810]) mp[now^1145141919810]=++cnt;
            ansp++;
            tot++;p[tot].u=i;p[tot].v=mp[now^1145141919810];
            adt(ansp,tot);
        //    cout<<i<<" "<<mp[now]<<endl;
        }
    }
    //dsu.n=cnt;dsu.init();
    for(int i=mx;i>=1;i--){
        //cout<<i<<endl;
        if (!hed[i]) continue;
        for(int j=hed[i];j;j=p[j].nxt) {
            add(p[j].u,p[j].v);
            //cout<<p[edge[i][j]].u<<" "<<p[edge[i][j]].v<<endl;
        }
        /*cout<<c[2]<<" "<<r[2]<<" "<<c[3]<<" "<<r[3]<<" "<<c[4]<<" "<<r[4]<<endl;
        cout<<rcnt<<endl;*/
        //cout<<dsu.siz[dsu.find(1)]<<endl;
        if (rcnt==n){cout<<i<<endl;return 0;}
    }
    cout<<0<<endl;
    return 0;
}