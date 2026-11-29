#pragma once
#include <string>
#include <iostream>

using namespace std;

int inputInt(string text, int min, int max);
int plusInt(string text);
double plusDouble(string text);
string inputString(string text);

inline void logInput(string text, string value) {
	cerr << text << value << '\n';
}

class redirect_output_wrapper
{
	ostream& stream;
	streambuf* const old_buf;
public:
	redirect_output_wrapper(ostream& src)
		:old_buf(src.rdbuf()), stream(src)
	{
	}
	~redirect_output_wrapper() {
		stream.rdbuf(old_buf);
	}
	void redirect(ostream& dest)
	{
		stream.rdbuf(dest.rdbuf());
	}
};
