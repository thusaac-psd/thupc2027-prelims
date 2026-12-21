#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<string> Begin;
vector<string> Target;
vector<int> ans;
int Times_begin[26] = {0};
int Times_target[26] = {0};

void cntbegin(string a)
{
	int length = a.size();
	for(int i = 0;i < length;i ++)
	{
		int pos = (a[i] - 'a');
		Times_begin[pos]++;
	}
	
}

void cnttarget(string a)
{
	int length = a.size();
	for(int i = 0;i < length;i ++)
	{
		int pos = (a[i] - 'a');
		Times_target[pos]++;
	}
	
}

int main() {
	
	int M;
	cin >> M;
	
	for(int i = 0;i < M ;i++)
	{
		string begin;
		string target;
		cin >> begin;
		cin >> target;
		Begin.push_back(begin);
		Target.push_back(target);
		ans.push_back(1);
	}
	
	for(int i = 0;i < M;i++)
	{
		cntbegin(Begin[i]);
		cnttarget(Target[i]);
		for(int j = 0;j < 26 ;j++)
		{
			if(Times_begin[j] % 2 != Times_target[j] % 2)
			{
				ans[i] = 0;
			}
			Times_begin[j] = {0};
			Times_target[j] = {0};
		}
	}
	
	for(int i = 0;i < M;i++) cout << ans[i] ;
	
	
	return 0;
}
