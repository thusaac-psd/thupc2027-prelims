// tuxiaolai
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

namespace TIO {
	const int siz = 1 << 20;
	char num[64], c;
	int f;
	struct IN {
		char buf[siz], *p1, *p2;
		IN() { p2 = p1 = buf; }
		void gc() { c = (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, siz,stdin), p1 == p2)) ? EOF : *p1++; }
		template<typename T>
		IN &operator>>(T &x) {
			x = 0, f = 1, gc();
			while ('0' > c || c > '9') {
				if (c == '-') f = -1;
				gc();
			}
			while ('0' <= c && c <= '9') x = (x << 3) + (x << 1) + c - '0', gc();
			x *= f;
			return *this;
		}
		IN &operator>>(string &s) {
			s = "", gc();
			while ('a' > c || c > 'z') gc();
			while ('a' <= c && c <= 'z') s += c, gc();
			return *this;
		}
	} tin;
	struct OUT;
	OUT &flush(OUT);
	struct OUT {
		char obuf[siz], *os;
		FILE *_file;
		bool _fflush;
		OUT(const bool _ff = false, FILE *F = stdout) { os = obuf, _file = F, _fflush = _ff; }
		void SetFile(FILE *F) { _file = F; }
		void flush_t() { fwrite(obuf, 1, os - obuf, _file), os = obuf; }
		void flush_f() { flush_t(), fflush(_file); }
		void pc(const char ch) { (os - obuf == siz ? flush_t() : void()), *os++ = ch; }
		~OUT() { flush_t(); }
		template<typename T>
		OUT &operator<<(T v) {
			if (!v) pc('0');
			f = 0;
			if (v < 0) {
				pc('-');
				while (v) num[f++] = '0' - (char)(v % 10), v /= 10;
			} else while (v) num[f++] = (char)(v % 10) + '0', v /= 10;
			for (int i = f - 1; ~i; i--) pc(num[i]);
			if (_fflush) flush_f();
			return *this;
		}
		OUT &operator<<(const char ch) {
			pc(ch);
			if (_fflush) flush_f();
			return *this;
		}
		OUT &operator<<(const char *s) {
			const auto n = strlen(s);
			if (!n) return *this;
			if (n > siz) {
				flush_t(), fwrite(s, 1, n, _file);
				return *this;
			}
			if (os + n > obuf + siz) flush_t();
			memcpy(os, s, n), os += n;
			if (_fflush) flush_f();
			return *this;
		}
		OUT &operator<<(const string &s) {
			*this << s.c_str();
			if (_fflush) flush_f();
			return *this;
		}
		using M = OUT& (*)(OUT &);
		OUT &operator<<(const M p) { return p(*this); }
	} tout, terr(true, stderr);
	OUT &flush(OUT &out) {
		return out.flush_f(), out;
	}
}

using TIO::tin;
using TIO::tout;
using TIO::terr;
using TIO::flush;

int main() {
    tout << "Mirror\n";
    return 0;
} // g++ solve.cpp -o solve -O2 -std=c++14 -Wall -Wextra -Wshadow -Wconversion -Wl,--stack=512000000