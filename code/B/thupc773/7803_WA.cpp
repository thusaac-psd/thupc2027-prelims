#include<cstdio>
#include<algorithm>
#include<cstring>
#include<set>
#include<map>
#include<vector>
using namespace std;
int n,stt[150005],l,r,mid;
char s[15000005];
unsigned long long hsh[15000005][2];
bool in_T[150005],v[150005],in_stk[150005];
int cnt,scc,dfn[150005],low[150005],stk[150005],top;
vector<int>e[150005];
void tarjan(int x){
    dfn[x]=low[x]=++cnt;
    in_stk[x]=v[x]=true;
    stk[++top]=x;
    for(auto y:e[x]){
        if(!v[y]){
            tarjan(y);
            low[x]=min(low[x],low[y]);
        }
        if(in_stk[y])low[x]=min(low[x],low[y]);
    }
    if(dfn[x]==low[x]){
        scc++;
        while(in_stk[x]){
            in_stk[stk[top]]=false;
            top--;
        }
    }
    return;
}
bool check(int L){
    set<pair<unsigned long long,unsigned long long>>s;
    map<unsigned long long,vector<int>>p;
    for(int i=1;i<=n;i++)in_T[i]=false,e[i].clear();
    for(int i=1;i<=n;i++)if(!s.count(make_pair(hsh[stt[i]+L-1][0],hsh[stt[i+1]-L][1]))){
        s.insert(make_pair(hsh[stt[i]+L-1][0],hsh[stt[i+1]-L][1]));
        in_T[i]=true;
        p[hsh[stt[i]+L-1][0]].push_back(i);
    }
    for(int i=1;i<=n;i++)if(p.count(hsh[stt[i+1]-L][1]))for(auto x:p[hsh[stt[i+1]-L][1]])e[i].push_back(x);
    for(int i=1;i<=n;i++)v[i]=false;
    cnt=scc=0;
    for(int i=1;i<=n;i++)if(!v[i] && in_T[i])tarjan(i);
    return scc==1;
}
int main(){
    scanf("%d",&n);
    stt[1]=1;
    l=0,r=15000001;
    for(int i=1;i<=n;i++){
        scanf("%s",s+stt[i]);
        stt[i+1]=strlen(s+stt[i])+stt[i];
        r=min(r,(int)strlen(s+stt[i])+1);
    }
    for(int i=1;i<=n;i++){
        unsigned long long x=0,b=1;
        for(int j=stt[i];j<stt[i+1];j++){
            x=x*30+(s[j]-'a'+1);
            hsh[j][0]=x;
        }
        x=0;
        for(int j=stt[i+1]-1;j>=stt[i];j--){
            x=x+b*(s[j]-'a'+1);
            hsh[j][1]=x;
            b*=30;
        }
        // for(int j=stt[i];j<stt[i+1];j++)printf("%llu ",hsh[j][0]);
        // printf("\n");
        // for(int j=stt[i];j<stt[i+1];j++)printf("%llu ",hsh[j][1]);
        // printf("\n");
    }
    while(r-l>1){
        mid=(l+r)/2;
        if(check(mid))l=mid;
        else r=mid;
    }
    printf("%d\n",l);
    return 0;
}