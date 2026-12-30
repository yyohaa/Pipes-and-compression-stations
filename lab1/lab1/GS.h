#pragma once
#include "Pipe.h"
#include "CS.h"
#include <vector>

using namespace std;

class GS {
	unordered_map<int, Pipe> pipes;
	unordered_map<int, CS> stations;
	
	int nextPipeId = 1;
	int nextCSId = 1;
	vector<vector<int>> buildGraph(vector<int>& ids) const;
	vector<int> sortGraph(const vector<vector<int>>& graph) const;
	void topologicalSort() const;
public:
	void menu();
	int findFreePipe(int diameter) const;
	void connect();
	void disconnect();
	void viewNetwork() const;

};