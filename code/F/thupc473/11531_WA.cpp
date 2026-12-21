#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int T,n,flg,cnt,tot,ans[2000005][3];
ll a[200005],c[2000005],sum = 0;
vector<int> v[2000005];
inline int ad(int x,int y,int z){
	++tot;
	ans[tot][0] = x,ans[tot][1] = y,ans[tot][2] = z;
	if(!z) return min(x,y);
	else return min(min(x,y),z);
}
int main(){
	//freopen("tmp.in","r",stdin);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin >> T;
    while(T--){
    	flg = sum = cnt = tot = 0;
	    cin >> n;
	    for(int i = 1;i <= n;i++) cin >> a[i],sum += a[i];
	    for(int i = 1;i <= n;i++){
	    	ll tmp = sum / a[i];
	    	while(!(tmp & 1)) tmp >>= 1;
	    	while(tmp % 3 == 0) tmp /= 3;
	    	if(sum % a[i] || tmp > 1){
				flg = 1;
				break;
			}
	    }
	    if(flg){
			cout << "No\n";
			continue;
		}
	    ll tmp = sum;
	    int t = 0,t2 = 0;
	    while(!(tmp & 1)) tmp >>= 1,t++;
	    while(tmp % 3 == 0) tmp /= 3,t2++;
	    for(int i = 0;i <= t;i++){
	    	ll pw = 1;
			for(int j = 0;j <= t2;j++){
				c[++cnt] = sum / (1ll << i) / pw;
				pw *= 3;
			}
		}
	    sort(c + 1,c + cnt + 1);
	    for(int i = 1;i <= cnt;i++) while(v[i].size()) v[i].pop_back();
	    for(int i = 1;i <= n;i++) a[i] = lower_bound(c + 1,c + cnt + 1,a[i]) - c,v[a[i]].push_back(i);
		int bef = 1;
	    for(int i = 1;i < cnt;i++){
	    	int t2 = lower_bound(c + 1,c + cnt + 1,c[i] * 2) - c,t3 = lower_bound(c + 1,c + cnt + 1,c[i] * 3) - c,l2 = 0,l3 = 0;
	    	if(sum % (c[i] * 2)) l2 = 1;
	    	if(sum % (c[i] * 3)) l3 = 1;
	    	//cerr << v[i].size() << '?' << c[i] << ' ';
	    	if(l2){
	    		if(v[i].size() % 3 != 0 || v[i].size() && l3){
	    			flg = 1;
	    			break;
	    		}
	    		for(int j = 0;j < v[i].size();j += 3) v[t3].push_back(ad(v[i][j],v[i][j + 1],v[i][j + 2]));
	    		continue;
	    	}else if(l3){
	    		if(v[i].size() % 2 != 0 || v[i].size() && l2){
	    			flg = 1;
	    			break;
	    		}
	    		for(int j = 0;j < v[i].size();j += 2) v[t2].push_back(ad(v[i][j],v[i][j + 1],0));
	    		continue;
	    	}
			if(v[i].size() % 3 == 1){
				if(v[i].size() == 1){
					flg = 1;
					break;
				}
	    		for(int j = v[i].size() - 4;j < v[i].size();j += 2) v[t2].push_back(ad(v[i][j],v[i][j + 1],0));
	    		for(int j = 0;j < 4;j++) v[i].pop_back();
	    	}else if(v[i].size() % 3 == 2){
	    		for(int j = v[i].size() - 2;j < v[i].size();j += 2) v[t2].push_back(ad(v[i][j],v[i][j + 1],0));
	    		for(int j = 0;j < 2;j++) v[i].pop_back();
	    	}
	    	if(v[t2].size() == 1){
	    		if(v[i].size() < 6){
	    			flg = 1;
	    			break;
	    		}
	    		for(int j = v[i].size() - 6;j < v[i].size();j += 2) v[t2].push_back(ad(v[i][j],v[i][j + 1],0));
	    		for(int j = 0;j < 6;j++) v[i].pop_back();
	    	}
	    	for(int j = 0;j < v[i].size();j += 3){
	    		v[t3].push_back(ad(v[i][j],v[i][j + 1],v[i][j + 2]));
	    	}
	    }
	    if(flg){
			cout << "No\n";
			continue;
		}
		cout << "Yes\n" << tot << '\n';
		for(int i = 1;i <= tot;i++){
			if(!ans[i][2]) cout << "2 ";
			else cout << "3 ";
			cout << ans[i][0] << ' ' << ans[i][1];
			if(ans[i][2]) cout << ' ' << ans[i][2];
			cout << '\n';
		}
	}
	return 0;
}