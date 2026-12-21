#include<bits/stdc++.h>
using namespace std;
char s[100004];
int main(){
    int n;scanf("%d",&n);
    vector<pair<int,int> >vec;
    for(int i=3;i<=n;i+=3)vec.push_back({i-2,i-1}),vec.push_back({i-1,i});
    if(n%3>0)vec.push_back({n,n});
    printf("%d\n",vec.size());
    for(auto[l,r]:vec)printf("%d %d\n",l,r);
    fflush(stdout);
    scanf("%s",s);
    int t=0;
    for(int i=3;i<=n;i+=3,t+=2){
        if(s[t]=='0'&&s[t+1]=='1'){
            printf("%d",i);
            return 0;
        }
        if(s[t]=='1'&&s[t+1]=='1'){
            printf("%d",i-1);
            return 0;
        }
        if(s[t]=='1'&&s[t+1]=='0'){
            printf("%d",i-2);
            return 0;
        }
    }
    printf("%d",n-(s[t]=='0'));
}