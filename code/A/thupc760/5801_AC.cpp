#include<bits/stdc++.h>
using ll=long long;
using ull=unsigned long long;
using namespace std;
const int N=1e6+5;
int T,cnta[27],cntb[27],visa[27],visb[27];
string a,b,ta,tb;
int main(){
    ios::sync_with_stdio(0),cin.tie(0);
    // freopen("test.in","r",stdin);
    // freopen("test.out","w",stdout);
    cin>>T;
    while(T--){
        //2 problem
        //1. aa bb-> null null
        //2. ab ba-> 0
        cin>>a>>b;
        memset(cnta,0,sizeof(cnta));
        memset(cntb,0,sizeof(cntb));
        // memset(visa,0,sizeof(visa));
        // memset(visb,0,sizeof(visb));
        ta=tb="";
        int lena=a.length(),lenb=b.length();
        for(int i=0;i<lena;++i)cnta[a[i]-'a'+1]++;//visa[a[i]-'a'+1]=1;
        for(int i=0;i<lenb;++i)cntb[b[i]-'a'+1]++;//visb[b[i]-'a'+1]=1;        
        // bool flaga=1,flagb=1,flagc=1;
        bool flag=0;
        for(int i=1;i<=26;++i){
            if(cnta[i]%2!=cntb[i]%2){
                // flaga=0;
                flag=1;
                break;
            }
            // if(cnta[i]%2==1)flagb=0;
        }
        if(flag)cout<<0;
        else cout<<1;
        // if(!flaga){cout<<0;continue;}
        // if(!flagb){cout<<1;continue;}
        // for(int i=1;i<=26;++i){
        //     if(visa[i]!=visb[i]){flagc=0;break;}
        // }
        // if(flagc)cout<<1;
        // else cout<<0;
        // for(int i=0;i<lena;++i){
        //     if(cnta[a[i]-'a'+1]%2==1){
        //         ta+=a[i];
        //         cnta[a[i]-'a'+1]=0;
        //     }
        // }
        // lena=ta.length();

        // for(int i=0;i<lenb;++i){
        //     if(cntb[b[i]-'a'+1]%2==1){
        //         tb+=b[i];
        //         cntb[b[i]-'a'+1]=0;
        //     }
        // }
        // lenb=tb.length();

        // cout<<a<<' '<<b<<'\n';
        // cout<<ta<<' '<<tb<<'\n';

        
        // if(lena!=lenb){cout<<0;continue;}
        // if(ta==tb){cout<<1;continue;}
        // // if(lena<3){cout<<0;continue;}
        // string tnb=tb+tb;
        // if(tnb.find(ta)==string::npos)cout<<0;
        // else cout<<1;
        // // cout<<ta<<' '<<tb<<'\n';
    }
    return 0;
}