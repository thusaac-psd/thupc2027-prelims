#include<iostream>
using namespace std;
int n, T, op[400000], step;
char s[400000];
void opm(int lpos, int rpos);
void opl(int pos)
{
	while(pos < n && s[pos] == '0')
		pos++;
	if(pos >= n)
		return;
	if(pos == n-1 || s[pos+1] == '0')
	{
		op[step] = pos-2;
		op[step+1] = pos-1;
		step+=2;
		opl(pos+2);
		return;
	}
	if(pos == n-2)
	{
		op[step] = pos+1;
		step++;
		return;
	}
	if(s[pos+2] == '0' && pos == 2)
	{
		op[step] = 0;
		op[step+1] = 2;
		step+=2;
		s[0] = '1';
		opm(0,5);
		return;
	}
	if(s[pos+2] == '0')
	{
		op[step] = 1;
		op[step+1] = 0;
		op[step+2] = pos;
		step+=3;
		opl(pos+3);
		return;
	}
	op[step] = pos+1;
	step++;
	opl(pos+3);
	return;
}
void opr(int pos)
{
	while(pos >= 0 && s[pos] == '0')
		pos--;
	if(pos < 0)
		return;
	if(pos == 0 || s[pos-1] == '0')
	{
		op[step] = pos+2;
		op[step+1] = pos+1;
		step+=2;
		opr(pos-2);
		return;
	}
	if(pos == 1)
	{
		op[step] = pos-1;
		step++;
		return;
	}
	if(s[pos-2] == '0' && pos == n-3)
	{
		op[step] = n-1;
		op[step+1] = n-3;
		step+=2;
		s[n-1] = '1';
		opm(n-6,n-1);
		return;
	}
	if(s[pos-2] == '0')
	{
		op[step] = n-2;
		op[step+1] = n-1;
		op[step+2] = pos;
		step+=3;
		opr(pos-3);
		return;
	}
	op[step] = pos-1;
	step++;
	opr(pos-3);
	return;
}
void opm(int lpos, int rpos)
{
	while(lpos >= 0 && s[lpos] == '0')
		lpos--;
	if(lpos < 0)
	{
		opl(rpos);
		return;
	}
	while(rpos < n && s[rpos] == '0')
		rpos++;
	if(rpos >= n)
	{
		opr(lpos);
		return;
	}
	if(lpos == 0 || s[lpos-1] == '0')
		if(rpos == n-1 || s[rpos+1] == '0')
		{
			if(lpos == 0)
			{
				op[step] = rpos-2;
				op[step+1] = rpos-1;
				step+=2;
				s[lpos+1] = '1';
				opm(lpos+1,rpos+2);
			}
			else
			{
				op[step] = lpos+2;
				op[step+1] = lpos+1;
				step+=2;
				s[rpos-1] = '1';
				opm(lpos-2,rpos-1);
			}
			return;
		}
		else if(rpos == n-2 || s[rpos+2] == '0')
		{
			op[step] = lpos+2;
			op[step+1] = lpos+1;
			op[step+2] = rpos;
			step+=3;
			opm(lpos-1,rpos+3);
			return;
		}
		else
		{
			op[step] = rpos+1;
			step++;
			opm(lpos, rpos+3);
			return;
		}
	if(lpos == 1 || s[lpos-2] == '0')
	{
		if(rpos == n-1 || s[rpos+1] == '0')
		{
			op[step] = rpos-2;
			op[step+1] = rpos-1;
			op[step+2] = lpos;
			step+=3;
			opm(lpos-3,rpos+1);
			return;
		}
		else if(lpos == 1 && rpos == n-2)
		{
			op[step] = 0;
			op[step+1] = n-1;
			step+=2;
			return; 
		}
		else if((rpos == n-2 || s[rpos+2] == '0') && lpos + rpos < n)
		{
			op[step] = lpos+2;
			op[step+1] = lpos+1;
			op[step+2] = rpos;
			step+=3;
			opm(lpos-1,rpos+3);
			return;
		}
		else if(rpos == n-2 || s[rpos+2] == '0')
		{
			op[step] = rpos-2;
			op[step+1] = rpos-1;
			op[step+2] = lpos;
			step+=3;
			opm(lpos-3,rpos+1);
			return;
		}
		else
		{
			op[step] = rpos+1;
			step++;
			opm(lpos, rpos+3);
			return;
		}
	}
	op[step] = lpos-1;
	step++;
	opm(lpos-3,rpos);
	return;
}
int main()
{
	cin >> T;
	while(T--)
	{
		cin >> n >> s;
		step = 0;
		int flag = 0; 
		if(s[0] == s[1])
		{
			if(s[0] == '1')
				if(s[2] == '1') 
				{
					op[0] = 1;
					step++;
					opl(3);
				}
				else
				{
					op[0] = 0;
					step++;
					opl(3);
				}
			else
				opl(2);
			flag = 1;
		}
		else if(s[n-1] == s[n-2])
		{
			if(s[n-1] == '1')
			{
				if(s[n-3] == '1')
					op[0] = n-2;
				else
					op[0] = n-1;
				step++;
				opr(n-4);
			}
			else
				opr(n-3);
			flag = 1;
		}
		else
		{
			for(int i = 1; i < n-3; i++)
				if(s[i] == s[i+1] && s[i+1] == s[i+2])
				{
					flag = 1;
					if(s[i] == '1')
					{
						op[0] = i+1;
						step++;
					}
					opm(i-1,i+3);
					break;
				}
		}
		if(!flag)
			cout << -1;
		else
		{
			cout << step << endl;
			for(int i = 0; i < step; i++)
				cout << op[step-1-i] + 1 << " ";
		}
		cout << endl;
	}
}