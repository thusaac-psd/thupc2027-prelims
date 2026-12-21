#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+5;
vector<pair<int,int> > s;
int t[maxn]; 
int main()
{
    int n;
    cin>>n;  
    for(int i=1;i<=n/2;i++)
        s.push_back({i,n/2+i-1});
    char a[maxn];
    if(n&1)
        s.push_back({n,n});
    int m=s.size();
    cout<<m<<endl;
    for(auto [l,r]:s)
        cout<<l<<' '<<r<<endl;
    int pd=0;
        for(int i=1;i<=m;i++)
    {
        cin>>a[i]; 
    }
    for(int i=1;i<m;i++)    
        if(a[i]=='1')
            pd=1; 
    if((n&1)&&pd==0)
    {
        if(a[n/2+1]=='1')
            cout<<n<<endl;
        else
            cout<<n-1<<endl;
    }
    else
    {
        if(a[1]=='0')
        {
            // cout<<"QWQ\n";
            for(int i=1;i<=n;i++)
            {
                // cout<<a[i]<<'\n';
                if(a[i]=='1')
                    return cout<<i+n/2-1<<endl,0;
                if(i>n/2)
                    return cout<<i+n/2-1<<endl,0;
            }
        }
        else
        {
            for(int i=1;i<=n;i++)
                if(a[i]=='0')
                    return cout<<i-1<<endl,0;
                else if(i>n/2)
                    return cout<<i+n/2-1<<endl,0;
        }
    }
    return 0;
}