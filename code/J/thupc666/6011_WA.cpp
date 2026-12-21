#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=3e5+5;
int a[N], b[N], c[N], top;
vector<int> ans;
int main(){
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while(T--){
        int n;
        cin >> n;
        string s;
        cin >> s;
        s="#"+s;
        int rv=0;
        for(int i=1; i<=n; ++i){
            b[i]=s[i]^'0';
        } 
        do{
            ans.clear();
            for(int i=1; i<=n; ++i){
                a[i]=b[i];
            }
        
            int tag=0, pos=0;
            if(a[1]==a[2]) tag=1;
            else if(a[n-1]==a[n]) tag=2;
            else{
                for(int i=1; i+2<=n; ++i){
                    if(a[i]==a[i+1]&&a[i+1]==a[i+2]){
                        tag=3;
                        pos=i;
                        break;
                    }
                }
            }
            if(!tag){
                cout << "-1\n";
                continue;
            }
            if(tag==2){
                rv^=1;
                reverse(a+1, a+n+1);
            }
            if(tag==3){
                int i=pos, j=pos;  
                while(i>1){
                    while(j<n&&a[i]==a[j+1]) j++;
                    int k=i-1; assert(a[i]!=a[k]);
                    int ni=-1, nj=-1;
                    while(k>1&&a[k-1]!=a[i]) k--;
                    assert(k>=i-2);
                    if(k==i-1){
                        ans.push_back(i+1);
                        a[i]^=1, a[i+1]^=1, a[j]^=1;
                        ni=k, nj=i+1;
                    }else{
                        ans.push_back(j-1);
                        a[i]^=1, a[j-1]^=1, a[j]^=1;
                        ni=k, nj=i;
                    }
                    i=ni, j=nj;
                }
            }
            if(a[1]==a[2]&&a[1]!=a[3]){
                ans.push_back(1);
                a[1]^=1, a[2]^=1;
            }
            if(a[1]==1){
                ans.push_back(2);
                a[1]^=1, a[2]^=1, a[3]^=1;
            }
            for(int i=4; i<=n; ++i){
                if(a[i]==0) continue;
                if(i+2<=n&&a[i]&&a[i+1]&&a[i+2]){
                    ans.push_back(i+1);
                    a[i]^=1, a[i+1]^=1, a[i+2]^=1;
                    continue;
                }
                if(i+1<=n&&a[i]&&a[i+1]){
                    if(i+1==n){
                        ans.push_back(i+1);
                        a[i]^=1, a[i+1]^=1;
                    }else{
                        ans.push_back(2);
                        a[1]^=1, a[2]^=1, a[i-1]^=1;
                        ans.push_back(i);
                        a[i-1]^=1, a[i]^=1, a[i+1]^=1;
                        ans.push_back(1);
                        a[1]^=1, a[2]^=1;
                    }
                    continue;
                }
                ans.push_back(i-2);
                a[i-2]^=1, a[i-1]^=1;
                ans.push_back(i-1);
                a[i-2]^=1, a[i-1]^=1, a[i]^=1;
            }
            reverse(ans.begin(), ans.end());
            if(rv){
                for(auto &z:ans){
                    z=n+1-z;
                }
                reverse(a+1, a+n+1);
            }
            for(int i=1; i<=n; ++i){
                // cout << a[i] << " \n"[i==n];
                assert(a[i]==0);
            }
            rv^=1;
            reverse(b+1, b+n+1);
        }while(ans.size()>=n);
        cout << ans.size() << '\n';
        for(auto z:ans){
            cout << z << ' ';
        }
        cout << '\n';
    }
    return 0;
}
/*
001100
111100
000100
000111
000000


0000000000??

+10

000000000010
000000001110
000000000000

+110

0000000000110
1100000001110
0000000001110
0000000000000

3*0 can deal with almost anything

00 easy

01
000/111

0111 easy

0110110111
0110110000
0110111110
0110001100
0111111100

01010101010101000
01010101010101111
01010101010100010
01010101010111110
01010101010001100


00000
00111
00001
11101
00101

10100

*/