#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

int n;
int m;
int l[100010],r[100010];
int md[20][100010];
int sm[100010];
string s;
int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    cin >> n;
    if(n==2){
        cout << 1 << endl;
        cout << "1 1" << endl;
        cin >> s;
        if(s[0]=='1'){
            cout << 1 << endl;
        }else{
            cout << 2 << endl;
        }
        return 0;
    }
    ++m;
    l[m]=1;
    r[m]=2;
    int mn=(n%2)?n:(n-1);
    for(int i=2;i<n;i+=2){
        ++m;
        l[m]=i;
        r[m]=min(i+2,mn);
    }
    cout << m << endl;
    for(int i=1;i<=m;i++){
        cout << l[i] << " " << r[i] << endl;
    }
    cin >> s;
    s=' '+s;
    for(int i=1;i<=m;i++){
        if(s[i]=='1'){
            sm[l[i]]++;
            sm[r[i]+1]--;
        }else{
            sm[1]++;
            sm[l[i]]--;
            sm[r[i]+1]++;
            sm[n+1]--;
        }
    }
    for(int i=1;i<=n;i++){
        sm[i]+=sm[i-1];
    }
    for(int i=1;i<=n;i++){
        if(sm[i]==m){
            cout << i << endl;
            return 0;
        }
    }
    return 0;
}