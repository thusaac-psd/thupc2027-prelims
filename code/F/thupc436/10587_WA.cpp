#include<bits/stdc++.h>
#define int long long
using namespace std;
struct node{
    int cnt;
    vector<int> idx;
};
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int t;
	cin>>t;
	while(t--){
		int n;
		cin>>n;
		vector<int> pw2,pw3;
		set<int> st,st2,st3;
		for(int now=2;now<=1e18;now*=2) pw2.push_back(now),st.insert(now);
		for(int now=3;now<=1e18;now*=3) pw3.push_back(now),st.insert(now);
		set<int> bst;
		st.insert(0);bst.insert(0);
		for(const int &i:pw2){
			for(const int &j:pw3){
				if((__int128)i*(__int128)j<=1e18) st.insert(i*j),bst.insert(i*j);
				else break;
			}
		}
		int sum=0;
		map<int,node> mp;
		for(int i=1;i<=n;i++){
			int x;
			cin>>x;
			mp[x].cnt++;
			mp[x].idx.push_back(i);
			sum+=x;
		}
		if(!st.count(sum)){
            cout<<"No\n";
            continue;
		}
		bool flag=1;
		vector<node> ans;
        while(mp.size()!=1){
            auto it=mp.begin();
            int ncnt=it->second.cnt,nval=it->first;
            vector<int> nidx;
            swap(nidx,it->second.idx);
            mp.erase(it);
            sort(nidx.begin(),nidx.end());
            if(bst.count(ncnt)){
                if(st.count(ncnt/2+mp[nval*2].cnt)){
                    while(!nidx.empty()){
                        vector<int> ls(2);
                        ls[1]=nidx.back();
                        nidx.pop_back();
                        ls[0]=nidx.back();
                        nidx.pop_back();
                        ans.push_back({2,ls});
                        mp[2*nval].cnt++;
                        mp[2*nval].idx.push_back(ls[0]);
                    }
                }
                else if(st.count(ncnt/3+mp[nval*3].cnt)){
                    while(!nidx.empty()){
                        vector<int> ls(3);
                        ls[2]=nidx.back();
                        nidx.pop_back();
                        ls[1]=nidx.back();
                        nidx.pop_back();
                        ls[0]=nidx.back();
                        nidx.pop_back();
                        ans.push_back({3,ls});
                        mp[3*nval].cnt++;
                        mp[3*nval].idx.push_back(ls[0]);
                    }
                }
                else{
                    while(!nidx.empty()){
                        vector<int> ls(2);
                        ls[1]=nidx.back();
                        nidx.pop_back();
                        ls[0]=nidx.back();
                        nidx.pop_back();
                        ans.push_back({2,ls});
                        mp[2*nval].cnt++;
                        mp[2*nval].idx.push_back(ls[0]);
                    }
                }
            }
            else if(st.count(ncnt)){
                if(ncnt&1){
                    while(!nidx.empty()){
                        vector<int> ls(3);
                        ls[2]=nidx.back();
                        nidx.pop_back();
                        ls[1]=nidx.back();
                        nidx.pop_back();
                        ls[0]=nidx.back();
                        nidx.pop_back();
                        ans.push_back({3,ls});
                        mp[3*nval].cnt++;
                        mp[3*nval].idx.push_back(ls[0]);
                    }
                }
                else{
                    while(!nidx.empty()){
                        vector<int> ls(2);
                        ls[1]=nidx.back();
                        nidx.pop_back();
                        ls[0]=nidx.back();
                        nidx.pop_back();
                        ans.push_back({2,ls});
                        mp[2*nval].cnt++;
                        mp[2*nval].idx.push_back(ls[0]);
                    }
                }
            }
            else{
                flag=0;
                break;
            }
        }
        while(mp.begin()->second.cnt!=1){
            auto it=mp.begin();
            int ncnt=it->second.cnt,nval=it->first;
            vector<int> nidx;
            swap(nidx,it->second.idx);
            mp.erase(it);
            sort(nidx.begin(),nidx.end());
            if(bst.count(ncnt)){
                if(st.count(ncnt/2+mp[nval*2].cnt)){
                    while(!nidx.empty()){
                        vector<int> ls(2);
                        ls[1]=nidx.back();
                        nidx.pop_back();
                        ls[0]=nidx.back();
                        nidx.pop_back();
                        ans.push_back({2,ls});
                        mp[2*nval].cnt++;
                        mp[2*nval].idx.push_back(ls[0]);
                    }
                }
                else if(st.count(ncnt/3+mp[nval*3].cnt)){
                    while(!nidx.empty()){
                        vector<int> ls(3);
                        ls[2]=nidx.back();
                        nidx.pop_back();
                        ls[1]=nidx.back();
                        nidx.pop_back();
                        ls[0]=nidx.back();
                        nidx.pop_back();
                        ans.push_back({3,ls});
                        mp[3*nval].cnt++;
                        mp[3*nval].idx.push_back(ls[0]);
                    }
                }
                else{
                    while(!nidx.empty()){
                        vector<int> ls(2);
                        ls[1]=nidx.back();
                        nidx.pop_back();
                        ls[0]=nidx.back();
                        nidx.pop_back();
                        ans.push_back({2,ls});
                        mp[2*nval].cnt++;
                        mp[2*nval].idx.push_back(ls[0]);
                    }
                }
            }
            else if(st.count(ncnt)){
                if(ncnt&1){
                    while(!nidx.empty()){
                        vector<int> ls(3);
                        ls[2]=nidx.back();
                        nidx.pop_back();
                        ls[1]=nidx.back();
                        nidx.pop_back();
                        ls[0]=nidx.back();
                        nidx.pop_back();
                        ans.push_back({3,ls});
                        mp[3*nval].cnt++;
                        mp[3*nval].idx.push_back(ls[0]);
                    }
                }
                else{
                    while(!nidx.empty()){
                        vector<int> ls(2);
                        ls[1]=nidx.back();
                        nidx.pop_back();
                        ls[0]=nidx.back();
                        nidx.pop_back();
                        ans.push_back({2,ls});
                        mp[2*nval].cnt++;
                        mp[2*nval].idx.push_back(ls[0]);
                    }
                }
            }
            else{
                flag=0;
                break;
            }
        }
        if(flag){
            cout<<"Yes\n"<<ans.size()<<'\n';
            for(auto [type,ls]:ans){
                cout<<type<<' ';
                for(const int &i:ls){
                    cout<<i<<' ';
                }
                cout<<'\n';
            }
        }
        else cout<<"No\n";
	}
}
