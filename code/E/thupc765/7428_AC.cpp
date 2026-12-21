#include <iostream>
#include <string.h>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <math.h>
using namespace std;
int n;
string s;
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>n;
    if(n==2)
    {
        cout<<1<<'\n'<<"1 1"<<endl;
        int op;
        cin>>op;
        if(op==1) cout<<1<<endl;
        else cout<<2<<endl;
        return 0;
    }
    cout<<(n+1)/2<<'\n';
    cout<<"2 3\n";
    for(int i=3;i<=n;i+=2) cout<<i<<" "<<min(n,i+2)<<'\n';
    cout.flush();
    cin>>s;
    s=" "+s;
    for(int i=1;i<=(n+1)/2;i++)
    {
        if(s[i]=='1'&&i!=(n+1)/2&&s[i+1]=='1')
        {
            cout<<2*i+1<<endl;
            return 0;
        }
        else if(s[i]=='1')
        {
            cout<<2*i<<endl;
            return 0;
        }
    }
    cout<<1<<endl;
    return 0;
}