#include<iostream>
using namespace std;

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int n;
    cin>>n;
    int m=(n+1)/2;
    cout<<m<<endl;
    for(int i=1; i<=m; i++)
    {
        cout<<i<<" "<<i+m-1<<endl;
    }
    string s;
    cin>>s;
    s=' '+s;
    int l=0, cnt=0;
    for(int i=1; i<=m; i++)
    {
        if(s[i]=='1')
        {
            if(!l)
            {
                l=i;
            }
            cnt++;
        }
    }
    int ans=-1;
    if(!l)ans=2*m;
    else if(l==1)ans=cnt;
    else ans=m+l-1;
    cout<<ans<<endl;
    return 0;
}