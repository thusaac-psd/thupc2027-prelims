#include <bits/stdc++.h>
using namespace std;
string calc(string s){
    string st;
    for(char c:s){#include <bits/stdc++.h>
using namespace std;
string calc(string s){
    string st;
    for(char c:s){
        if(st.size()>=2&&st[st.size()-2]==c){
            st.pop_back();
            st.pop_back();
            st.push_back(c);
        }else{
            st.push_back(c);
        }
    }
    return st;
}
signed main()
{
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int t;
    cin>>t;
    while(t--){
        string s,t;
        cin>>s>>t;
        map<char,bool>ss,st;
        for(char c:s){
            ss[c]^=1;
        }
        for(char c:t){
            st[c]^=1;
        }
        for(int i=0;i<26;i++){
            if(ss[i+'a']!=st[i+'a']){
                goto end;
            }
        }
        cout<<1;
        continue;
        end:{
            cout<<0;
        };
    }
	return 0;
}
        if(st.size()>=2&&st.back()==c){
            int qwq=st.back();
            st.pop_back();
            st.pop_back();
            st.push_back(qwq);
        }else{
            st.push_back(c);
        }
    }
    return st;
}
signed main()
{
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int t;
    cin>>t;
    while(t--){
        string s,t;
        cin>>s>>t;
        if(calc(s)==calc(t)){
            cout<<1;
        }else{
            cout<<0;
        }
    }
	return 0;
}