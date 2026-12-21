#include<bits/stdc++.h>
using namespace std;
#define homo_number 114514
#define mod 998244353
//#define mod 1000000007
//#define int long long
int n,len;
string res;
signed main()
{
    cin>>n;
    cout<<(n+1)/2<<'\n';
    len=n/2;
    for(int i = 1; i+len-1 < n; i++) cout<<i<<" "<<i+len-1<<'\n';
    cin>>res;
    res=' '+res;
    if(res[1]=='1'&&res[(n+1)/2]=='1')
    {
        cout<<len<<'\n';
        return 0;
    }
    for(int i = 1; i+len-1 < n-1; i++)
    {
        if(res[i]=='0'&&res[i+1]=='1')
        {
            cout<<i+len<<'\n';
            return 0;
        }
        if(res[i]=='1'&&res[i+1]=='0')
        {
            cout<<i<<'\n';
            return 0;
        }
    }
    cout<<n<<'\n';
    return 0;
}