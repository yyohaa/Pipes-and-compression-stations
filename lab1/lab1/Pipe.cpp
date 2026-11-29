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

void addPipe(Pipe& pipe) {
	cout << "add a pipe\n";
	pipe.setName(inputString("enter name: "));
	pipe.setLen(plusDouble("enter length (km): "));
	pipe.setD(plusInt("enter diameter (mm): "));
	pipe.setStatePipe(inputInt("is a pipe under repair (1-yes, 0-no): ", 0, 1));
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

void addNewPipe(unordered_map<int, Pipe>& pipes, int& nextPipeId) {
	Pipe p;
	addPipe(p);
	p.setId(nextPipeId);
	pipes[p.getId()] = p;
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
	if (pipes.erase(id) == 0) {
		cout << "pipe not found\n";
		return;
	}
	cout << "pipe deleted\n";
}

vector <int> findPipesByName(const unordered_map<int, Pipe>& pipes, string name) {
	vector <int> found;
	for (const auto& item : pipes) {
		if (item.second.getName() == name) {
			found.push_back(item.first);
		}
	}
	return found;
}

vector <int> findPipesByState(const unordered_map<int, Pipe>& pipes, bool state) {
	vector <int> found;
	for (const auto& item : pipes) {
		if (item.second.getStatePipe() == state) {
			found.push_back(item.first);
		}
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

bool hasId(const vector<int>& ids, int id) {
	for (int number : ids) {
		if (number == id) {
			return true;
		}
	}
	return false;
}

vector<int> selectPipeIds(const vector<int>& found) {
	vector<int> selected;
	int count = inputInt("how many pipes? (0-cancel): ", 0, (int)found.size());
	while ((int)selected.size() < count) {
		int id = plusInt("enter ID from results: ");
		if (!hasId(found, id) || hasId(selected, id)) {
			cout << "wrong ID\n";
			continue;
		}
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
	if (filter == 1)
		found = findPipesByName(pipes, inputString("enter name: "));
	else
		found = findPipesByState(pipes, inputInt("in repair (1/0): ", 0, 1));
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