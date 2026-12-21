#include<bits/stdc++.h>
using namespace std;
string A,B;
int Num[40];
int main(){
    int T;cin>>T;
    while(T--){
        cin>>A>>B;
        for(int i=0;i<A.size();i++)
            Num[A[i]-'a'+1]^=1;
        for(int i=0;i<B.size();i++)
            Num[B[i]-'a'+1]^=1;
        int ok=1;
        for(int i=1;i<=26;i++)
            ok&=Num[i]==0;
        memset(Num,0,sizeof(Num));
        cout<<ok;
    }
}