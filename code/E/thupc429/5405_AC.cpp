#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e5+7;
int n;
int use[MAXN];
int d[MAXN];
int main(){
    cin>>n;
    cout<<(n+1)/2<<endl;
    for(int i=1;i<=(n+1)/2;i++){
        cout<<i<<" "<<i+(n+1)/2-1<<endl;
    }
    string s;
    cin>>s;
    for(int i=1;i<=(n+1)/2;i++){
        if(s[i-1]=='1'){
            d[1]++;
            d[i]--;
            d[i+(n+1)/2]++;
        }
        else{
            d[i]++;
            d[i+(n+1)/2]--;
        }
    }
    for(int i=1;i<=n;i++){
        use[i]=use[i-1]+d[i];
        if(!use[i]){
            cout<<i<<endl;
            return 0;
        }
    }
    return 0;
}