#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int t;
string a,b;
int mpa[26],mpb[26];
int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    cin >> t;
    while(t-->0){
        memset(mpa,0,sizeof(mpa));
        memset(mpb,0,sizeof(mpb));
        cin >> a >> b;
        for(int i=0;i<a.size();i++){
            mpa[a[i]-'a']++;
        }
        for(int i=0;i<b.size();i++){
            mpb[b[i]-'a']++;
        }
        int flag=1;
        for(int i=0;i<26;i++){
            if(mpa[i]%2!=mpb[i]%2){
                flag=0;
                break;
            }
        }
        if(flag) cout << 1;
        else cout << 0;
    }
    return 0;
}