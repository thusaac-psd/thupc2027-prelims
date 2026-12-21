#include <cstring>
#include <string>
#include <stdio.h>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <stack>
#include <queue>
#include <limits.h>
#include <list>
#include <set>
#include <map>
#include <unordered_map>
#include <bitset>
#include <random>
#include <vector>
#include <cassert>
#define sc scanf 
#define pr printf 
#define v1 first 
#define v2 second 
#define ll long long 
#define IINF 0x3f3f3f3f
#define INF 0x3f3f3f3f3f3f3f3f
#define lowbit(x) ((x)&(-(x)))
using namespace std;
const int N=40,M=65;
const int K=2e5+5;
ll a[K];
pair<int,int> rg[N];
vector<int> cnt[M][N];
ll num[K];
int main(){
    int t;sc("%d",&t);
    while(t--){
        int n;sc("%d",&n);
        for(int i=1; i <= n; i++)sc("%lld",&a[i]);
        a[n+1]=0;
        for(int i=1; i <= n; i++)a[n+1]+=a[i];
        for(int i=1; i <= n+1; i++){
            ll cur=a[i];
            int cnt1=0;
            while(cur%2==0)cur/=2,++cnt1;
            int cnt2=0;
            while(cur%3==0)cur/=3,++cnt2;
            num[i]=cur;
            rg[i]={cnt1,cnt2};
        }
        bool ok=1;
        for(int i=1; i <= n; i++){
            ok&=num[i]==num[n+1];
            ok&=rg[i].v1<=rg[n+1].v1&&rg[i].v2<=rg[n+1].v2;
        }
        if(!ok){
            pr("No\n");
            continue;
        }
        for(int i=1; i <= n; i++)cnt[rg[i].v1][rg[i].v2].push_back(i);
        vector<pair<int,vector<int>>> ans;
        ok=1;
        // for(int i=0; i <= rg[n+1].v1; i++){
        //     for(int j=0; j <= rg[n+1].v2; j++){
        //         cout << cnt[i][j].size()<<" ";
        //     }cout << endl;
        // }
        for(int j=0; j < rg[n+1].v2; j++){
            for(int i=0; i < rg[n+1].v1; i++){
                while(cnt[i][j].size()>3||cnt[i][j].size()==2){
                    int x=cnt[i][j].back();cnt[i][j].pop_back();
                    int y=cnt[i][j].back();cnt[i][j].pop_back();
                    ans.push_back({2,{x,y}});
                    cnt[i+1][j].push_back(min(x,y));
                }
                if(cnt[i][j].size()%3){
                    ok=0;break;
                }
            }
            if(cnt[rg[n+1].v1][j].size()%3){
                ok=0;break;
            }
            if(!ok)break;
            for(int i=0; i <= rg[n+1].v1; i++){
                for(int l=0; l < cnt[i][j].size(); l+=3){
                    int x=cnt[i][j][l];
                    int y=cnt[i][j][l+1];
                    int z=cnt[i][j][l+2];
                    ans.push_back({3,{x,y,z}});
                    cnt[i][j+1].push_back(min(x,min(y,z)));
                }
                // cnt[i][j].clear();
            }
            // for(int i=0; i <= rg[n+1].v1; i++){
            //     for(int j=0; j <= rg[n+1].v2; j++){
            //         cout << cnt[i][j].size()<<" ";
            //     }cout << endl;
            // }
        }
        for(int i=0; i < rg[n+1].v1; i++){
            if(cnt[i][rg[n+1].v2].size()&1){
                ok=0;break;
            }
            for(int l=0; l < cnt[i][rg[n+1].v2].size(); l+=2){
                int x=cnt[i][rg[n+1].v2][l];
                int y=cnt[i][rg[n+1].v2][l+1];
                cnt[i+1][rg[n+1].v2].push_back({min(x,y)});
                ans.push_back({2,{x,y}});
            }
        }
        for(int i=0; i <= rg[n+1].v1; i++){
            for(int j=0; j <= rg[n+1].v2; j++)if(cnt[i][j].size())cnt[i][j].clear();
        }
        if(!ok){
            pr("No\n");continue;
        }
        pr("Yes\n");
        pr("%d\n",(int)ans.size());
        for(auto y:ans){
            sort(y.v2.begin(),y.v2.end());
            pr("%d ",y.v1);
            for(auto z:y.v2)pr("%d ",z);pr("\n");
        }
    }
    return 0;
}