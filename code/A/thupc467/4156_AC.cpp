#include<bits/stdc++.h>

using namespace std;

typedef long long ll;

void solve()
{
    
    string a,b; cin>>a>>b;

    vector<int> va(26),vb(26);

    int lena=a.size(),lenb=b.size();
    
    if(lena%2!=lenb%2){
        cout<<"0";
        return ;
    }

    for(int i=0;i<lena;i++) va[a[i]-'a']++;

    for(int i=0;i<lenb;i++) vb[b[i]-'a']++;

    for(int i=0;i<26;i++){
        int x=0;
        if(abs(va[i]-vb[i])%2!=0){
            cout<<"0";
            return ;
        }
    }

    cout<<1;

}

int main()
{
    int t=1; cin>>t;

    while(t--){
        solve();
    }
}