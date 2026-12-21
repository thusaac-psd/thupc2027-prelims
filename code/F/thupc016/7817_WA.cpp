#include<bits/stdc++.h>
#define pii pair<int,int>
#define ll long long
using namespace std;
const int maxn=200010;
const int maxm=75;
int n;
ll val[maxn],Sum;
set<int>S[maxm][maxm];
pii makeS(ll Sum){
    int num2=0,num3=0;
    ll tmp=Sum;
    while(tmp%2==0)tmp/=2,++num2;
    while(tmp%3==0)tmp/=3,++num3;
    if(tmp!=1)return {-1,-1};
    return {num2,num3};
}
struct OPT{
    int A,B,C;
};
vector<OPT>ANS;
void MERGE2(int i,int j){
    int A=*S[i][j].begin();S[i][j].erase(A);
    int B=*S[i][j].begin();S[i][j].erase(B);
    ANS.push_back((OPT){A,B,0});
    S[i+1][j].insert(A);
}
void MERGE3(int nowI,int nowJ){
    int A,B,C;
    A=*S[nowI][nowJ].begin();S[nowI][nowJ].erase(A);
    B=*S[nowI][nowJ].begin();S[nowI][nowJ].erase(B);
    C=*S[nowI][nowJ].begin();S[nowI][nowJ].erase(C);
    ANS.push_back((OPT){A,B,C});
    S[nowI][nowJ+1].insert(A);
}
int main(){
    int T;cin>>T;
    while(T--){
        ANS.clear();
        cin>>n;Sum=0;
        for(int i=1;i<=n;i++)scanf("%lld",&val[i]),Sum+=val[i];
        ll tmpSum=Sum;
        int flag1ToContinue=0;
        while(tmpSum%2==0)tmpSum/=2;
        while(tmpSum%3==0)tmpSum/=3;
        for(int i=1;i<=n;i++)if(val[i]%tmpSum!=0){puts("No");flag1ToContinue=1;break;}else val[i]/=tmpSum;Sum/=tmpSum;
        if(flag1ToContinue)continue;
        int ok=1;
        auto p=makeS(Sum);
        if(p.first==-1){puts("No");continue;}
        int num2=p.first,num3=p.second;
        for(int i=0;i<=p.first;i++)
            for(int j=0;j<=p.second;j++)
                S[i][j].clear();
        for(int i=1;i<=n;i++){
            auto p=makeS(val[i]);
            if(p.first==-1 || p.first>num2 || p.second>num3)ok=0;
            else S[p.first][p.second].insert(i);
        }
        if(ok!=1){puts("No");continue;}
        for(int i=0;i<=p.first;i++){
            ll Need=0;
            if(i==p.first)Need++;
            // cerr<<"i="<<i<<endl;
            for(int j=p.second;j>=0;j--){
                // cerr<<"j="<<j<<" Need="<<Need<<' '<<S[i][j].size()<<endl;
                if(S[i][j].size()<Need){
                    Need-=S[i][j].size();
                }else{
                    int now=Need,nowI=i,nowJ=j;
                    while(1){
                        while(now>=3){
                            now-=3;
                            MERGE3(nowI,nowJ);
                        }
                        nowJ++;
                        now=S[nowI][nowJ].size();
                        if(now<=2)break;
                    }
                    if(S[nowI][nowJ].size()>=2){
                        if(nowI==p.first&&nowJ==p.second);
                        else MERGE2(nowI,nowJ);
                    }
                    Need=0;
                    while(S[i][j].size()>=2){
                        MERGE2(i,j);
                    }
                    if(S[i][j].size()==1 && (i!=p.first||j!=p.second))++Need;
                }
                Need*=3;
                if(Need>n){
                    puts("No");
                    goto End;
                }
            }
        }
        puts("Yes");
        cout<<ANS.size()<<endl;
        for(auto o:ANS){
            if(o.C==0){
                printf("2 %d %d\n",o.A,o.B);
            }else{
                printf("3 %d %d %d\n",o.A,o.B,o.C);
            }
        }
        End:;
    }
}