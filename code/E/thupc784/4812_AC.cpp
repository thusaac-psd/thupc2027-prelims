#include<bits/stdc++.h>
using namespace std;
char s[100004];
int l=1,r;
int main(){
    int n;
    scanf("%d",&n);
    int m=(n+1)/2;
    vector<pair<int,int> >vec;
    for(int i=1;i<=m;i++)vec.push_back({i,i+m-1});
    printf("%d\n",m);
    for(auto[l,r]:vec)printf("%d %d\n",l,r);
    fflush(stdout);
    scanf("%s",s+1);
    while(l<=m&&s[l]=='0')l++;
    if(l>m){printf("%d\n",n);return 0;}
    r=l;while(r<=m&&s[r]=='1')r++;
    if(l==1){
        printf("%d\n",r-1);
        return 0;
    }
    printf("%d\n",l+m-1);
}