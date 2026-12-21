#include<bits/stdc++.h>
using namespace std;
#define int long long
int t,a,b;
string c,d;
int gea[1005],geb[1005];
signed main(){
    scanf("%lld",&t);
    while(t--){
        cin>>c>>d;
        a=c.size();
        b=d.size();
        for(int i='a';i<='z';i++){
            gea[i]=0;
            geb[i]=0;
        }
        for(int i=0;i<a;i++){
            gea[c[i]]++;
            if(gea[c[i]]>=2)gea[c[i]]-=2;
        }
        for(int i=0;i<b;i++){
            geb[d[i]]++;
            if(geb[d[i]]>=2)geb[d[i]]-=2;
        }
        int sm=1;
        for(int i='a';i<='z';i++){
            if(gea[i]!=geb[i])sm=0;
        }
        printf("%lld",sm);
    }
}