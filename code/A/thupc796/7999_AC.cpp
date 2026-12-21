    #include<bits/stdc++.h>
    #define int long long
    #define pb push_back
    #define pk pop_back()
    #define fast() ios_base::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
    using namespace std;
    const int mod=31536000;
    const int N=2e6+66;
    const int INF=1e18;

    string a,b,ans;

    bool same(string a,string b){
        int cnt[30]={0};
        for(char ch:a)cnt[ch-'a'+1]++;
        for(char ch:b)cnt[ch-'a'+1]--;
        for(int i=1;i<=26;i++){
            if (cnt[i]%2!=0)return false;
        }
        return true;
    }

    void solve(){
        cin>>a>>b;
        if(same(a,b))ans+='1';
        else ans+='0';
    }

    void _out(){
        cout<<ans<<'\n';
    }

    signed main(){
        fast();
        int T=1;
        cin>>T;
        while(T--) solve();
        _out();
        return 0;
    }
