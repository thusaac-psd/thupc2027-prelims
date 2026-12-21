#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e5+10;
signed main()
{
    int n;
    cin>>n;
    int m=(n+1)/2,c=0;
    cout<<m<<endl;   
    for(int i=1;i<m;i++)   
        cout<<i+1<<" "<<i+m<<endl;
    cout<<m+1<<" "<<n<<endl;
    string s;
    cin>>s;
    for(int i=0;i<m;i++)
        if(s[i]=='1')
            c++;
    int p;
    if(s[0]=='1') p=c+1;
    else if(!c) p=1;
    else
    {
        int j=1;
        while(s[j-1]=='0') j++;
        p=m+j;
    }
    cout<<p<<endl;
    return 0;
}