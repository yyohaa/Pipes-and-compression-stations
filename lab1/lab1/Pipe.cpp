#include "Pipe.h"
#include <iostream>
#include "Input.h"
#include <vector>

using namespace std;

void Pipe::view() const {
	cout << "\npipe\n";
	cout << "ID: " << id << endl;
	cout << "name: " << name << endl;
	cout << "length: " << len << endl;
	cout << "diameter: " << d << endl;
	cout << "under repair? - " << (statePipe ? "yes" : "no") << endl;
}

int inputDiameter() {
	cout << "1. 500 mm\n";
	cout << "2. 700 mm\n";
	cout << "3. 1000 mm\n";
	cout << "4. 1400 mm\n";
	cout << "0. back\n";
	int act = inputInt("choose diameter: ", 0, 4);
	if (act == 0) return 0;
	int diameters[] = { 500, 700, 1000, 1400 };
	return diameters[act];
}

bool addPipe(Pipe& pipe, int diameter) {
	

	pipe.setName(inputString("enter name: "));
	pipe.setLen(plusDouble("enter length (km): "));
	int d = diameter == 0 ? inputDiameter() : diameter;
	if (d == 0) return false;
	pipe.setD(d);
	pipe.setStatePipe(diameter == 0 ?
		inputInt("under repair (1/0): ", 0, 1) : false);

	return true;
}

void editPipe(Pipe& pipe) {
	while (true) {
		pipe.view();
		cout << "\n1. Change repair status\n";
		cout << "0. Back\n";
		int act = inputInt("please, choose: ", 0, 1);
		if (act == 0) return;
		bool newState = inputInt(
			"is pipe under repair? (1-yes, 0-no): ", 0, 1);
		if (newState != pipe.getStatePipe()) {
			pipe.setStatePipe(newState);
			cout << "pipe changed\n";
		}
		else {
			cout << "no changes were applied\n";
		}
	}
}

void addNewPipe(unordered_map<int, Pipe>& pipes, int& nextPipeId, int diameter) {
	Pipe p;
	if (!addPipe(p, diameter)) return;
	p.setId(nextPipeId);
	pipes[nextPipeId] = p;
	nextPipeId++;
	cout << "pipe added, ID: " << p.getId() << endl;
}

void viewPipes(const unordered_map<int, Pipe>& pipes) {
	if (pipes.empty()) {
		cout << "\nno pipes added\n";
		return;
	}
	for (const auto& item : pipes) {
		item.second.view();
	}
}

void editSelectedPipe(unordered_map<int, Pipe>& pipes) {
	if (pipes.empty()) {
		cout << "no pipes added\n";
		return;
	}
	viewPipes(pipes);
	int id = plusInt("enter pipe id: ");

	if (pipes.count(id) == 0) {
		cout << "pipe not found\n";
		return;
	}
	editPipe(pipes[id]);
}

void deleteSelectedPipe(unordered_map<int, Pipe>& pipes) {
	if (pipes.empty()) {
		cout << "no pipes added\n";
		return;
	}
	viewPipes(pipes);
	int id = plusInt("enter pipe id: ");
	if (!pipes.count(id)) {
		cout << "pipe not found\n";
		return;
	}
	if (pipes[id].getFrom() != 0) {
		cout << "disconnect pipe first\n";
		return;
	}
	pipes.erase(id);
	cout << "pipe deleted\n";
}

template <typename T>
using Filter = bool(*)(const Pipe& pipe, T param);

bool checkName(const Pipe& pipe, string name) {
	return pipe.getName() == name;
}
bool checkState(const Pipe& pipe, bool state) {
	return pipe.getStatePipe() == state;
}

template <typename T>
vector <int> findPipes(const unordered_map<int, Pipe>& pipes, Filter<T> f, T param) {
	vector <int> found;
	for (const auto& item : pipes) {
		if (f(item.second, param))
			found.push_back(item.first);
	}
	return found;
}


void viewFoundPipes(const unordered_map<int, Pipe>& pipes, const vector<int>& found) {
	if (found.empty()) {
		cout << "no pipes found\n";
		return;
	}
	for (int id : found) {
		if (pipes.count(id) !=0) {
			pipes.at(id).view();
		}
	}
}


bool hasId(const unordered_map<int, bool>& ids, int id) {
	return ids.count(id) != 0;
}

vector<int> selectPipeIds(const vector<int>& found) {
	vector<int> selected;
	unordered_map<int, bool> ids;
	for (int id : found)
		ids[id] = false;

	int count = inputInt("how many pipes? (0-cancel): ", 0, (int)found.size());
	while ((int)selected.size() < count) {
		int id = plusInt("enter ID from results: ");
		if (!hasId(ids, id) || ids[id]) {
			cout << "wrong ID\n";
			continue;
		}
		ids[id] = true;
		selected.push_back(id);
	}
	return selected;
}

void editManyPipes(unordered_map<int, Pipe>& pipes, const vector<int>& ids) {
	if (ids.empty()) return;
	bool state = inputInt("new repair status (1-yes, 0-no): ", 0, 1);
	for (int id : ids) {
		if (pipes.count(id) != 0) {
			pipes[id].setStatePipe(state);
		}
	}
	cout << "pipes updated\n";
}

void deleteManyPipes(unordered_map<int, Pipe>& pipes, const vector<int>& ids) {
	if (ids.empty()) return;
	for (int id : ids) {
		if (pipes.count(id) && pipes.at(id).getFrom() != 0) {
			cout << "disconnect pipes first\n";
			return;
		}
	}
	for (int id : ids) {
		pipes.erase(id);
	}
	cout << "pipes deleted\n";
}

void batchPipeMenu(unordered_map<int, Pipe>& pipes, const vector<int>& found) {
	while (true) {
		vector<int> current;
		for (int id : found) {
			if (pipes.count(id) != 0) {
				current.push_back(id);
			}
		}
		if (current.empty()) {
			cout << "no pipes left from search\n";
			return;
		}
		cout << "\n1. Edit all found\n";
		cout << "2. Edit selected\n";
		cout << "3. Delete all found\n";
		cout << "4. Delete selected\n";
		cout << "0. Back\n";
		int act = inputInt("choose: ", 0, 4);
		if (act == 0) return;
		vector<int> selected = found;
		if (act == 2 || act == 4) {
			selected = selectPipeIds(found);
		}
		if (act == 1 || act == 2) 
			editManyPipes(pipes, selected);
		else 
			deleteManyPipes(pipes, selected);
	}
}

void searchPipes(unordered_map<int, Pipe>& pipes) {
	if (pipes.empty()) {
		cout << "no pipes added\n";
		return;
	}
	cout << "\n1. Search by name\n";
	cout << "2. Search by repair\n";
	int filter = inputInt("choose filter: ", 1, 2);
	vector<int> found;
	if (filter == 1) {
		string name = inputString("enter name: ");
		found = findPipes(pipes, checkName, name);
	}
	else {
		bool state = inputInt("in repair (1/0): ", 0, 1);
		found = findPipes(pipes, checkState, state);
	}
	viewFoundPipes(pipes, found);
	if (!found.empty()) batchPipeMenu(pipes, found);
}

void pipeMenu(unordered_map<int, Pipe>& pipes) {
	while (true) {
		cout << "\n1. Edit a pipe\n";
		cout << "2. Delete a pipe\n";
		cout << "3. Search pipes\n";
		cout << "0. Back\n";
		int act = inputInt("please, choose: ", 0, 3);
		if (act == 0) return;
		if (act == 1) editSelectedPipe(pipes);
		if (act == 2) deleteSelectedPipe(pipes);
		if (act == 3) searchPipes(pipes);
	}
}