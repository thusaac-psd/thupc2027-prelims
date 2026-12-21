#include <bits/stdc++.h>
#define For(i,a,b) for(int i=a;i<=b;i++)
#define Rev(i,a,b) for(int i=a;i>=b;i--)
using namespace std;

void Mian()
{
    int n;
    cin>>n;
    if(n%2==1) n++;
    cout<<n/2<<'\n';
    For(i,1,n/2){
        cout<<i<<' '<<i+n/2-1<<'\n';
    }
    cout.flush();
    string s;
    cin>>s;
    s=' '+s;
    if(s[1]=='0'){
        For(i,2,n/2){
            if(s[i]=='1'){
                cout<<i+n/2-1<<'\n';
                return;
            }
        }
        cout<<n<<'\n';
        return;
    }
    else{
        For(i,2,n/2){
            if(s[i]=='0'){
                cout<<i-1<<'\n';
                return;
            }
        }
        cout<<n/2<<'\n';
        return;
    }
}

int main()
{
    // freopen("1.in", "r", stdin);

    int T=1;
    // cin>>T;
    while(T--) Mian();
    return 0;
}