/*
	Copyright (C) 2026  Troubadour_Ggmz

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/
#include<bits/stdc++.h>
namespace GGMZ
{
	const int N = 2e5 + 5;
	int a[N], n, x;
	void work()
	{
		std::cin >> n;
		std::cout << (n + 1) / 2 << '\n';
		if (n == 1 || n == 2)
		{
			std::cout << "1 1" << std::endl;
			std::cin >> x;
			std::cout << 2 - x << std::endl;
			return;
		}
		for (int i = 1;i <= (n + 1) / 2;i++)
		{
			if (i == 1)
			{
				std::cout << "1 2\n";
			}
			else if (i == (n + 1) / 2)
			{

				std::cout << i * 2 - 2 << ' ' << i * 2 - 1 << std::endl;
			}
			else
			{
				std::cout << i * 2 - 2 << ' ' << i * 2 << '\n';
			}
		}
		std::string s;
		std::vector<int>g;
		std::cin >> s;
		for (int i = 0;s[i];i++)
		{
			if (s[i] == '1')g.push_back(i + 1);
		}
		if (g.size() == 0)std::cout << n << std::endl;
		else if (g.size() == 1)std::cout << g[0] * 2 - 1 << std::endl;
		else std::cout << g[0] * 2 << std::endl;
	}
}
int main()
{
	return GGMZ::work(), 0;
}