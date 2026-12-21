#include<bits/stdc++.h>
using namespace std;
#define maxn 200005
int T,x,y,n,m,s[maxn];
char ch[maxn];
vector<pair<int,int> >ans;
int main(){
    // scanf("%d",&T);
    T=1;
    while(T--){
        scanf("%d",&n);
        // if(n==1) {puts("0");continue;}
        ans.clear();
        int x=n/2;
        for(int i=1;i+x-1<n;i++) ans.push_back({i,i+x-1});
        printf("%d\n",ans.size());
        for(auto [l,r]:ans)
            printf("%d %d\n",l,r);
        fflush(stdout);
        scanf("%s",ch);
        int L=1,R=n;
        for(int i=0;i<ans.size();i++){
            auto [l,r]=ans[i];
            if(ch[i]=='0') s[l]++,s[r+1]--;
            else L=max(L,l),R=min(R,r);
        }
        for(int i=1;i<=n;i++) s[i]+=s[i-1];
        for(int i=L;i<=R;i++) if(!s[i]) {printf("%d\n",i);}
        fflush(stdout);
    }
    return 0;
}