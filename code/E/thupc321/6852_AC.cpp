#include<bits/stdc++.h>
using namespace std;
using ll=long long;
int n;

void solve1(){
    int cnt = n/2+1;
    cout << cnt << endl;
    cout << "1 2" << endl;
    for(int i = 2;i<cnt;i++){
        int l = (i-2)*2 + 2;
        int r = (i-2)*2 + 4;
        cout << l << ' ' << r << endl;
    }
    cout << n-1 << ' ' << n-1 << endl;
    string s;
    cin >> s;
    vector<int> pos;
    for(int i = 0;i<cnt;i++){
        if(s[i]=='1'){
            pos.push_back(i+1);
        }
    }
    if(pos.size()==0){
        cout << n << endl;
    }else if(pos.size()==1){
        int now = pos[0];
        cout << (now-1)*2+1 << endl;
    }else{
        cout << (pos[0]-1)*2+2 << endl;
    }
}
void solve2(){
    int cnt = n/2;
    cout << cnt << endl;
    if(n==2){
        cout << "1 1" << endl;
        string s;
        cin >> s;
        if(s[0]=='1'){
            cout << "1" << endl;
        }else{
            cout << "2" << endl;
        }
        return;
    }
    cout << "1 2" << endl;
    for(int i = 2;i<cnt;i++){
        int l = (i-2)*2+2;
        int r = (i-2)*2+4;
        cout << l << ' ' << r << endl;
    }
    cout << n-2 << ' ' << n-1 << endl;
    string s;
    cin >> s;
    vector<int> pos;
    for(int i = 0;i<cnt;i++){
        if(s[i]=='1'){
            pos.push_back(i+1);
        }
    }
    if(pos.size()==0){
        cout << n << endl;
        return;
    }
    if(pos.size()==1){
        cout << (pos[0]-1)*2+1 << endl;
    }
    if(pos.size()==2){
        cout << (pos[0]-1)*2+2 << endl;
    }
}
signed main(){
    cin.tie(0)->sync_with_stdio(0);
    cin >> n;
    if(n&1){
        solve1();
    }else{
        solve2();
    }
    
    return 0;
}