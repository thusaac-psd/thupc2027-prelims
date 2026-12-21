#include<bits/stdc++.h>
#define int long long
using namespace std;
int T,cnt[10010];
signed main(){
    cin.tie(0),cout.tie(0);ios::sync_with_stdio(false);
    cin>>T;
    for(int i=1;i<=T;i++){
        string A,B;
        cin>>A>>B;
        for(int j=0;j<26;j++){
            cnt[j]=0;
        }
        for(int j=0;j<A.size();j++){
            cnt[A[j]-'a']++;
        }
        for(int j=0;j<B.size();j++){
            cnt[B[j]-'a']++;
        }
        bool flag=1;
        for(int j=0;j<26;j++){
            if(cnt[j]&1) flag=0;
        }
        cout<<flag;
    }
    return 0;
}