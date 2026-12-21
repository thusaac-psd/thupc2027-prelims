#include<bits/stdc++.h>
#define For(i,a,b) for(int i=(a);i<=(b);++i)
#define Rof(i,a,b) for(int i=(a);i>=(b);--i)
using namespace std;
const int Maxn=2e5;

int n,m,L[Maxn+5],R[Maxn+5];
int s[Maxn+5],a[Maxn+5];

int main()
{
    // freopen("1.in","r",stdin);

    cin>>n;
    ++m,L[m]=1,R[m]=n/2;
    if(n%2==0)
    {
        int mid=n/2;
        For(i,1,mid-1) ++m,L[m]=i+1,R[m]=i+mid;
    }
    else
    {
        int mid=n/2;
        For(i,1,mid-1) ++m,L[m]=i+1,R[m]=i+mid;
        ++m,L[m]=n-1,R[m]=n-1;
    }
    cout<<m<<endl;
    For(i,1,m) cout<<L[i]<<' '<<R[i]<<endl;
    string s;
    cin>>s;
    For(i,1,m)
    {
        int p=s[i-1]-'0';
        if(p==0) a[L[i]]++,a[R[i]+1]--;
        else
        {
            a[1]++,a[L[i]]--;
            a[R[i]+1]++;
        }
    }
    For(i,1,n) a[i]+=a[i-1];
    For(i,1,n) if(!a[i]) {cout<<i<<endl; break;}
    return 0;
}