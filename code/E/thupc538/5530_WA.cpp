#include<bits/stdc++.h>
using namespace std;

int n;
signed main(){
	
	scanf("%d", &n);
	
	if(n == 2){
		
		printf("1\n1 1\n");
		fflush(stdout);
		char* s;
		scanf("%s", &s);
		if(s[0] == '1')printf("1");
		else printf("2");
		fflush(stdout);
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
	printf("%d\n2 3\n", m);
	fflush(stdout);
	for(int i = 3; i <= n; i += 2){
		
		printf("%d %d\n", i, min(i + 2, n));
		fflush(stdout);
	}
	
	
	char* s;
	scanf("%s", &s);
	vector<int>ans;
	for(int i = 0; i < m; i++){
		
		if(s[i] == '1')ans.push_back(i + 1);
	}
	
	if(ans.size() == 0)printf("1");
	else if(ans.size() == 1)printf("%d", ans[0] * 2);
	else if(ans.size() == 2)printf("%d", max(ans[1] * 2 - 1, n));
	
	fflush(stdout);
//	cout << ans;
	
	return 0;
}