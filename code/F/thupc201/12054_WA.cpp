#include<bits/stdc++.h>
using namespace std;

typedef long long i64;
typedef pair<int,int> pii;
const int _MAXn=2e5+100;
const int _MAXp2=80;
const int _MAXp3=50;

int n;
i64 num[_MAXn]; // gc only
vector<pii> seq; // clear last
int maxp2=0,maxp3=0;
int cnt[_MAXp2][_MAXp3],req[_MAXp2][_MAXp3];//(p2,p3)
i64 rsum[_MAXp2],csum[_MAXp3];
pii poi[_MAXp2][_MAXp3];
vector<int> cont[_MAXp2][_MAXp3];

i64 pwr2[_MAXn],pwr3[_MAXn];

pii decomp(i64 x){
    int p2=0,p3=0;
    while(x%2==0)x/=2,p2++;
    while(x%3==0)x/=3,p3++;
    if(x!=1)return {-1,-1};
    return {p2,p3};
}

void modify(int x,int y,i64 val){
    i64 delta=min({(i64)-cnt[x][y],val});
    delta=max(delta,0ll);
    // printf("cnt[%d][%d], %d->%d, delta=%d\n",x,y,cnt[x][y],cnt[x][y]+val,delta);
    cnt[x][y]+=val;
    i64 tmp=pwr2[x]*pwr3[y];
    rsum[x]-=delta*tmp;
    csum[y]-=delta*tmp;
}

bool cmp(pii a,pii b){
    if(a.first==b.first)return a.second>b.second;
    return a.first>b.first;
}

int Solve(){
    for(int i=0;i<=maxp2;i++)rsum[i]=0;
    for(int i=0;i<=maxp3;i++)csum[i]=0;
    for(int i=0;i<=maxp2;i++)for(int j=0;j<=maxp3;j++)cnt[i][j]=req[i][j]=0;
    for(int i=0;i<=maxp2;i++)for(int j=0;j<=maxp3;j++)cont[i][j].clear();
    for(int i=0;i<=maxp2;i++)for(int j=0;j<=maxp3;j++)poi[i][j]={0,0};
    maxp2=maxp3=0;
    seq.clear();
    
    scanf("%d",&n);
    for(int i=1;i<=n;i++)scanf("%lld",&num[i]);
    i64 gc=num[1];
    for(int i=2;i<=n;i++)gc=__gcd(gc,num[i]);
    i64 tsum=0;
    for(int i=1;i<=n;i++)tsum+=num[i]/=gc;
    seq.push_back(decomp(tsum));
    bool fail=false;
    if(seq[0].first==-1)fail|=true;
    for(int i=1;i<=n;i++){
        pii tmp=decomp(num[i]);
        if(tmp.first==-1)fail|=true;
        seq.push_back(tmp);
    }
    if(fail){
        printf("No\n");
        return 0;
    }

    vector<pii> reg;
    for(auto it:seq)reg.push_back(it);
    sort(reg.begin(),reg.end());
    reg.erase(unique(reg.begin(),reg.end()),reg.end());
    for(int i=0;i<=n;i++)maxp2=max(maxp2,seq[i].first),maxp3=max(maxp3,seq[i].second);
    for(int i=1;i<=n;i++)cnt[seq[i].first][seq[i].second]--;
    for(auto it:reg){
        int i=it.first,j=it.second;
        i64 tmp=pwr2[i]*pwr3[j]*cnt[i][j];
        rsum[i]-=tmp,csum[j]-=tmp;
    }
    cnt[seq[0].first][seq[0].second]++;
    priority_queue<pii,vector<pii>,less<pii>> qu;
    for(auto it:reg)qu.push(it);
    vector<pii> path;
    // for(int i=maxp2;i>=0;i--)for(int j=maxp3;j>=0;j--){
    while(!qu.empty()){
        pii it=qu.top();
        qu.pop();
        int i=it.first,j=it.second;
        if(!cnt[i][j])continue;
        if(cnt[i][j]<0)fail|=true;
        path.push_back(it);
        // printf("(%d,%d)\n",i,j);
        i64 cur=pwr2[i]*pwr3[j];
        i64 ctmp=0;
        if(csum[j]!=0)ctmp=min((csum[j]-1)/cur+1,(i64)cnt[i][j]);
        poi[i][j]={ctmp,cnt[i][j]-ctmp};
        modify(i-1,j,ctmp*2),cnt[i][j]-=ctmp,qu.push({i-1,j});
        modify(i,j-1,cnt[i][j]*3),cnt[i][j]-=cnt[i][j],qu.push({i,j-1});
    }
    if(fail){
        printf("No\n");
        return 0;
    }
    printf("Yes\n");
    sort(path.begin(),path.end(),cmp);
    struct node{
        int v1,v2,v3,v4;
    };
    vector<node> ans;
    for(int i=1;i<=n;i++)cont[seq[i].first][seq[i].second].push_back(i);
// for(int i=0;i<=maxp2;i++){for(int j=0;j<=maxp3;j++)printf("(%d,%d) ",poi[i][j].first,poi[i][j].second);printf("\n");}
    for(int o=0;o<=maxp2+maxp3;o++) for(int i=0;i<=maxp2;i++){
        int j=o-i;
        if(j>maxp3) continue;
        for(int t=0;t<poi[i][j].second;t++){
            int v1=cont[i][j-1].back();cont[i][j-1].pop_back();
            int v2=cont[i][j-1].back();cont[i][j-1].pop_back();
            int v3=cont[i][j-1].back();cont[i][j-1].pop_back();
            // printf("3 %d %d %d\n",v1,v2,v3);
            ans.push_back({3,v1,v2,v3});
            cont[i][j].push_back(min({v1,v2,v3}));
        }
        for(int t=0;t<poi[i][j].first;t++){
            int v1=cont[i-1][j].back();cont[i-1][j].pop_back();
            int v2=cont[i-1][j].back();cont[i-1][j].pop_back();
            // printf("2 %d %d\n",v1,v2);
            ans.push_back({2,v1,v2});
            cont[i][j].push_back(min(v1,v2));
        }
    }
    printf("%d\n",ans.size());
    for(auto it:ans){
        if(it.v1==2)printf("2 %d %d\n",it.v2,it.v3);
        else printf("3 %d %d %d\n",it.v2,it.v3,it.v4);
    }
    return 0;
}

int T;
int main(){
    pwr2[0]=pwr3[0]=1;
    for(int i=1;i<80;i++)pwr2[i]=pwr2[i-1]*2;
    for(int i=1;i<50;i++)pwr3[i]=pwr3[i-1]*3;
    scanf("%d",&T);
    while(T--){
        Solve();
    }
    return 0;
}