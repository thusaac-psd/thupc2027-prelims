#include<bits/stdc++.h>
using namespace std;

int n;
signed main(){
	
	cin >> n;
	
	if(n == 2){
		
		cout << "1\n1 1";
		string s;
		cin >> s;
		cout.flush();
		if(s[0] == '1')cout << "1";
		else cout << "2";
		return 0;
	}
	
	int m = n / 2 + (n & 1);
	
//	1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6
//	  1 1                        
//	    1 1 1                      
//	        1 1 1                  
//	            1 1 1              
//	                1 1 1          
//	                    1 1 1      
//	                        1 1 1
//	                            1 1
	cout << m << "\n2 3\n";
	cout.flush();
	for(int i = 3; i <= n; i += 2){
		
		cout << i << ' ' << min(i + 2, n) << '\n';
		cout.flush();
	}
	
	
	string s;
	cin >> s;
	vector<int>ans;
	for(int i = 0; i < m; i++){
		
		if(s[i] == '1')ans.push_back(i + 1);
	}
	
	cout.flush();
	
	if(ans.size() == 0)cout << 1;
	else if(ans.size() == 1)cout << ans[0] * 2;
	else if(ans.size() == 2)cout << max(ans[1] * 2 - 1, n);
	
//	cout << ans;
	
	return 0;
}