#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 1e5 + 10;

struct Q{
    int l, r;
    bool f;
}q[N];

int main(){
    int n;
    cin >> n;

    if(n == 2){
        cout << 1 << "\n";
        cout.flush();
        cout << 1  << " " << 1 << '\n';
        cout.flush();
        int t;
        cin >> t;
        if(t == 1)cout << 1  << '\n';
        else cout << 2 << '\n';
        cout.flush();
        return 0;
    }

    cout << n / 2 + n % 2 << '\n';
    cout.flush();
    int l, r,k = 0;
    l = 1, r = 2;
    for(; r <=  n - 1 ;){
        cout << l << " " << r << '\n';
        k++;
        q[k].l = l, q[k].r = r;
        cout.flush();
        l = r, r += 2;
    }
    if(r == n){
        k++;
        cout << n - 2 << " " << n - 1 << '\n';
        cout.flush();
        q[k].l = n - 2, q[k].r = n - 1;
    }
    if(r > n){
        k++;
        cout << n - 1  << " " << n << '\n';
        cout.flush();
        q[k].l = n - 1, q[k].r = n;
    }

    string s;
    cin >> s;
    int id1 = 0, id2 = 0;
    for(int i =  0; i < s.size(); i++){
        if(s[i] == '1'){
            if(!id1)id1 = i + 1;
            else id2 = i + 1;
        }
    }

    //cout << id1 << " " << id2 << " " << k << '\n';

    if(id1 && id2){
        cout << q[id1].r << '\n';
        cout.flush();
    }
    if(id1 && !id2){
        if(id1 == 1){
            cout << 1 << '\n';
            cout.flush();
        }
        else if(id1 == k){
            cout << q[k].r << '\n';
            cout.flush();
        }
        else {
            cout << q[id1].l + 1 << '\n';
            cout.flush();
        }
    }
    if(!id1 && !id2){
        cout << n << '\n';
        cout.flush();
    }
}