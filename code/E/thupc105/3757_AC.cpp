#include<bits/stdc++.h>
using namespace std;

int n,cnt[100001];
string s;

int main()
{
    ios::sync_with_stdio(false),cin.tie(0);
    cin>>n;
    cout<<(n+1>>1)<<"\n";
    for(int i=1;i<=(n+1>>1);i++)
        cout<<i<<" "<<min(n,i+(n-1>>1))<<"\n";
    cout<<flush;
    cin>>s;
    int cnt=0;
    for(char c:s)
        cnt+=c-'0';
    if(s[0]=='1')
        cout<<cnt<<"\n";
    else
        cout<<(2*(n+1>>1)-cnt)<<"\n";
    cout<<flush;
}