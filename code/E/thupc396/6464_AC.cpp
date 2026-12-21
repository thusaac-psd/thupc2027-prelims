#include<bits/stdc++.h>
using namespace std;
int n;
struct node{
    int l,r;
}ans[100005];
int sum[100005];
int main()
{
    cin>>n;
    int m=(n+1)/2;
    cout<<m<<endl;
    for(int i=1;i<=m;i++)
    {
        int l=i,r=i+m-1;
        ans[i].l=l,ans[i].r=r;
        cout<<l<<" "<<r<<endl;
    }
    fflush(stdout);
    for(int i=1;i<=m;i++)
    {
        char c;
        cin>>c;
        int l=ans[i].l,r=ans[i].r;
        if(c=='1')
        {
            sum[l]++;
            sum[r+1]--;
        }
        else
        {
            sum[1]++;
            sum[l]--;
            sum[r+1]++;
            sum[n+1]--;
        }
    }
    for(int i=1;i<=n;i++) sum[i]+=sum[i-1];
    for(int i=1;i<=n;i++)
    {
        if(sum[i]==m)
        {
            cout<<i<<endl;
            fflush(stdout);
            return 0;
        }
    }
    return 0;
}