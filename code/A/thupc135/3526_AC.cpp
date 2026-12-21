#include<bits/stdc++.h>
using namespace std;
const int N=2e5+7;
const int mod=1e9+7;
int t;
string a,b;
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>t;
    while(t--)
    {
        cin>>a>>b;
        int c[27]={0},d[27]={0};
        int l1=a.size();
        int l2=b.size();
        for(int i=0;i<l1;i++){
            c[a[i]-'a']++;
        }
        for(int i=0;i<l2;i++){
            d[b[i]-'a']++;
        }
        int f=0;
        for(int i=0;i<26;i++)
        {
            if((c[i]&&d[i]==0)||(d[i]&&c[i]==0)) {
                if((c[i]&1)||(d[i]&1))
                    {f=1;break;}
            }
            if((c[i]&&d[i])){
                if(((c[i]&1)&&(!(d[i]&1)))||((d[i]&1)&&(!(c[i]&1))))
                {
                    f=1;break;
                }
            }
        }
        if(((l1&1)==(l2&1))&&f==0 ) cout<<1;
        else cout<<0;
    }
    return 0;
}