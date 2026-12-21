#include<bits/stdc++.h>
using namespace std;
const int N=26+5;
int t;
string a,b;
int tot1[N],tot2[N];
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>t;
    while(t--){
        cin>>a>>b;
        for(int i=1;i<=26;i++){
            tot1[i]=tot2[i]=0;
        }
        for(int i=0;i<a.length();i++){
            tot1[a[i]-'a'+1]++;
        }
        for(int i=0;i<b.length();i++){
            tot2[b[i]-'a'+1]++;
        }
        int flag=0;
        for(int i=1;i<=26;i++){
            //cout<<tot1[i]<<" "<<tot2[i]<<"\n";
            if(tot1[i]%2!=tot2[i]%2){
                flag=1;
                cout<<0;
                //cout<<"#"<<i;
                break;
            }
        }
        //return 0;
        if(!flag){
            cout<<1;
        }
    }
    return 0;
}