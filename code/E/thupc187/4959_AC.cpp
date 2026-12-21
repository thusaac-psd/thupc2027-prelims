#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,cnt,l[1010100],r[1010100];
bool ok[1010100];
signed main()
{
	cin>>n;
	if(n==2)
    {
        cout<<1<<endl;
        cout<<"1 1"<<endl;
        string s;
        cin>>s;
        if(s=="1") cout<<1;
        else cout<<2;
        return 0;
    }
    int len=(n+1)/2;
	cout<<len<<endl;
	cout<<"1 2"<<endl;
	l[1]=1,r[1]=2;
	cnt=1;
	for(int i=2;i<n;i+=2)
    {
        if(i<n-2)
        {
            cout<<i<<" "<<i+2<<endl;
            l[++cnt]=i,r[cnt]=i+2;
        }
        else
        {
            cout<<i<<" "<<i+1<<endl;
            l[++cnt]=i,r[cnt]=i+1;
        }
    }
    string s;
    cin>>s;
    for(int i=1;i<=n;i++) ok[i]=1;
    for(int i=1;i<=cnt;i++)
    {
        if(s[i-1]=='1')
        {
            for(int j=1;j<=n;j++)
            {
                if(j<l[i]||j>r[i]) ok[j]=0;
            }
        }
        else
        {

            for(int j=l[i];j<=r[i];j++)
            {
                ok[j]=0;
            }
        }
    }
    for(int i=1;i<=n;i++)
    {
        if(ok[i])
        {
            cout<<i;
            return 0;
        }
    }
	return 0;
}
/*
3 3
1 2 3

*/
