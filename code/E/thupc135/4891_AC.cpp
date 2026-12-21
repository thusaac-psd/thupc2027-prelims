#include<bits/stdc++.h>
using namespace std;
const int N=1e5+7;
const int mod=1e9+7;
int n,m;
int cn[N][3];
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>n;
    m=(n+1)/2;
    cout<<m<<"\n";
    cout.flush();
    int be=1,en=min(n-1,1+((n+1)&1));
    for(int i=1;i<=m;i++)
    {
        cn[i][1]=be;
        cn[i][2]=en;
        cout<<be<<" "<<en<<"\n";
        cout.flush();
        be=en;
        en=min(en+2,n-1);
    }
    string s;
    cin>>s;
    for(int i=0;i<s.size();i++)
    {
        if(s[i]=='1')
        {
            if(cn[i+1][2]-cn[i+1][1]==0) {
                cout<<cn[i+1][1];
                return 0;
            }if(i<s.size()-1)
            {
                if(s[i+1]=='1') {
                    cout<<cn[i+1][2];
                    return 0;
                }else if(cn[i+1][2]-cn[i+1][1]==2){
                    cout<<cn[i+1][1]+1;
                    return 0;
                }else{
                    cout<<cn[i+1][1];
                    return 0;
                }
            }else{
                cout<<cn[i+1][2];
                return 0;
            }
        }
    }
    cout<<n;
    return 0;
}