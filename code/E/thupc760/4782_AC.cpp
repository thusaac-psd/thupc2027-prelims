#include<bits/stdc++.h>
using namespace std;
const int N = 1e5+10;
int n;
int main()
{
    cin>>n;
    cout<<((n-1)/2+1)<<"\n";
    for(int i = 1;i<=((n-1)/2+1);i++)cout<<i<<" "<<i+((n-1)/2+1)-1<<"\n";
    fflush(stdout);
    string s;cin>>s,s = " " +s;
    if(s[1]=='1')
    {
        int lst1 = n;
        for(int i = 1;i<=((n-1)/2+1);i++)if(s[i]=='1')lst1 = i;
        cout<<lst1<<"\n";
        fflush(stdout);
    }
    else
    {
        if(s.find('1')==string::npos){cout<<n<<"\n";fflush(stdout);return 0;}
        int lst0 = 1;
        for(int i = 1;i<=((n-1)/2+1);i++)if(s[i]=='1'){lst0 = i-1;break;}
        cout<<lst0+((n-1)/2+1)<<"\n";
        fflush(stdout);
    }
    return 0;
}