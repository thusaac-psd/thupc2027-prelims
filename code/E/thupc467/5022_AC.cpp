#include<bits/stdc++.h>

using namespace std;

typedef long long ll;

void solve()
{
    int n; cin>>n;

    if(n%2){
        int x=(n+1)/2;

        cout<<x<<endl;

        for(int i=1;i<=x;i++){
            cout<<i<<" "<<i+x-1<<endl;
        }

        string s; cin>>s;

        int len=s.size();
        int ans=0;
        if(s[0]=='1'){
            int i=0;
            while(i+1<len&&s[i]==s[i+1]){
                i++;
            }
            ans=i+1;
        }else{
            int i=len-1;
            while(i-1>=0&&s[i]==s[i-1]){
                i--;
            }
            ans=i+x;
        }
        cout<<ans<<endl;
    }else{
        int x=n/2;

        cout<<x<<endl;

        for(int i=1;i<=x;i++){
            cout<<i<<" "<<i+x-1<<endl;
        }

        string s; cin>>s;

        int len=s.size();

        int ans=0;

        if(s[0]=='1'){
            int i=0;
            while(i+1<len&&s[i]==s[i+1]){
                i++;
            }
            ans=i+1;
        }else if(s[len-1]=='1'){
            int i=len-1;
            
            while(i-1>=0&&s[i]==s[i-1]){
                i--;
            }

            ans=i+x;
        }else{
            ans=n;
        }

        cout<<ans<<endl;
    }

}

int main()
{
    int t=1; //cin>>t;

    while(t--){
        solve();
    }
}