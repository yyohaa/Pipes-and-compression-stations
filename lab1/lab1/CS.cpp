#include "CS.h"
#include <iostream>
#include <unordered_map>
#include "Input.h"

using namespace std;

void CS::view() const {
	cout << "\nCS\n";
	cout << "ID: " << id << endl;
	cout << "name: " << name << endl;
	cout << "total of workshops: " << squant << endl;
	cout << "total of working workshops: " << wsquant << endl;
	cout << "class: " << type << endl;
}

void addCS(CS& cs) {
	cout << "add a compression station\n";
	cs.setName(inputString("enter a name: "));
	int total = plusInt("enter total number of workshops: ");
	cs.setSquant(total);
	cs.setWsquant(inputInt("enter working total of workshops: ", 0, total));
	string className = inputString("enter class: ");
	cs.setType(className[0]);
}

void addNewCS(unordered_map<int,CS>& stations, int& nextId) {
	CS cs{};
	addCS(cs);
	cs.setId(nextId);
	stations[cs.getId()] = cs;
	nextId++;
	cout << "CS added, ID: " << cs.getId() << endl;
}

void viewStations(const unordered_map<int, CS>& stations) {
	if (stations.empty()) {
		cout << "\nno stations added\n";
		return;
	}
	for (const auto& item : stations) {
		item.second.view();
	}
}

void editCS(CS& cs) {
	cs.view();
	cout << "\n1.start workshop\n";
	cout << "2.stop workshop\n";
	int act = inputInt("please, choose: ", 1, 2);
	if (act == 1) {
		if (cs.getWsquant() < cs.getSquant()) {
			cs.setWsquant(cs.getWsquant() + 1);
			cout << "workshop started\n";
		}
		else {
			cout << "all workshops are already working\n";
		}
	}
	else {
		if (cs.getWsquant() > 0) {
			cs.setWsquant(cs.getWsquant() - 1);
			cout << "workshop stopped\n";
		}
		else {
			cout << "there are no working workshops\n";
		}
	}
}

bool hasConnections(const unordered_map<int, Pipe>& pipes, int id) {
	for (const auto& item : pipes) {
		if (item.second.getFrom() == id ||
			item.second.getTo() == id)
			return true;
	}
	return false;
}

void disconnectStation(unordered_map<int, Pipe>& pipes, int id) {
	for (auto& item : pipes) {
		Pipe& p = item.second;
		if (p.getFrom() == id || p.getTo() == id) {
			p.setFrom(0);
			p.setTo(0);
		}
	}
}

void editSelectedCS(unordered_map<int,CS>& stations, unordered_map<int, Pipe>& pipes) {
	viewStations(stations);
	int id = plusInt("enter CS ID: ");
	
	if (stations.empty()) {
		cout << "no stations added\n";
		return;
	}
	if (hasConnections(pipes, id)) {
		cout << "CS is connected. Disconnect and delete?\n";
		if (inputInt("1-yes, 0-no: ", 0, 1) == 0) return;
		disconnectStation(pipes, id);
	}

	stations.erase(id);
	cout << "CS deleted\n";
}

void deleteSelectedCS(unordered_map<int, CS>& stations, unordered_map<int, Pipe>& pipes) {
	if (stations.empty()) {
		cout << "no stations added\n";
		return;
	}
	viewStations(stations);
	int id = plusInt("enter CS ID to delete: ");
	if (stations.count(id) == 0) {
		cout << "CS not found\n";
		return;
	}
	stations.erase(id);
	cout << "CS deleted\n";
}

void findStationsByName(const unordered_map<int, CS>& stations) {
	string name = inputString("enter name: ");
	int found = 0;
	for (const auto& item : stations) {
		const CS& cs = item.second;
		if (cs.getName() == name) {
			cs.view();
			found++;
		}
	}
	if (found == 0) cout << "no stations found\n";
}

int unusedPercent(const CS& cs) {
	if (cs.getSquant() == 0) return 0;
	return (cs.getSquant() - cs.getWsquant()) * 100 / cs.getSquant();
}

void findStationsByPercent(const unordered_map<int, CS>& stations) {
	int percent = inputInt("unused percent (0-100): ", 0, 100);
	int found = 0;
	for (const auto& item : stations) {
		const CS& cs = item.second;
		if (unusedPercent(cs) == percent) {
			cs.view();
			found++;
		}
	}
	if (found == 0) cout << "no stations found\n";
}

void searchStations(const unordered_map<int, CS>& stations) {
	if (stations.empty()) {
		cout << "no stations added\n";
		return;
	}
	cout << "\n1. Search by name\n";
	cout << "2. Search by unused percent\n";
	int act = inputInt("choose filter: ", 1, 2);

	if (act == 1) findStationsByName(stations);
	else findStationsByPercent(stations);
}

void stationMenu(unordered_map<int, CS>& stations, unordered_map<int, Pipe>& pipes) {
	cout << "\n1. Edit a CS\n";
	cout << "2. Delete a CS\n";
	cout << "3. search stations\n";
	cout << "0. Back\n";
	int act = inputInt("please, choose: ", 0, 3);
	if (act == 1) editSelectedCS(stations, pipes);
	if (act == 2) deleteSelectedCS(stations, pipes);	
	if (act == 3) searchStations(stations);
}
