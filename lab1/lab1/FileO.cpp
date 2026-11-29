#include "FileO.h"
#include "Input.h"
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

using namespace std;


void savePipe(const Pipe& pipe, ofstream& file) {
    file << pipe.getId() << '\n';
    file << pipe.getName() << '\n';
    file << pipe.getLen() << '\n';
    file << pipe.getD() << '\n';
    file << pipe.getStatePipe() << '\n';
}

void saveCS(const CS& cs, ofstream& file) {
    file << cs.getId() << '\n';
    file << cs.getName() << '\n';
    file << cs.getSquant() << '\n';
    file << cs.getWsquant() << '\n';
    file << cs.getType() << '\n';
}

void Save(const unordered_map<int, Pipe>& pipes, 
    const unordered_map<int, CS>& stations, int nextPipeId, int nextCSId) {
    ofstream file("data.txt");
    if (!file) { 
        cout << "\nfile error\n"; 
        return; 
    }

    file << "PIPES\n" << pipes.size() << '\n';
    file << nextPipeId - 1 << '\n';
    for (const auto& item : pipes) savePipe(item.second, file);
    file << "CS\n" << stations.size() << '\n';
    file << nextCSId - 1 << '\n';
    for (const auto& item : stations) saveCS(item.second, file);
    file.close();
    cout << (file ? "\ndata was saved\n" : "\nfile write error\n");
}

bool loadPipe(ifstream& file, Pipe& pipe) {
    int id, diameter, state;
	double length;
	string name;

    if (!(file >> id)) return false;
    file.ignore();
	getline(file, name);

    if (!(file >> length >> diameter >> state)) 
        return false;
    if (id <= 0 || name.empty() || length <= 0 || diameter <= 0) 
        return false;
    if (state != 0 && state != 1) 
        return false;

	pipe.setId(id);
	pipe.setName(name);
	pipe.setLen(length);
	pipe.setD(diameter);
	pipe.setStatePipe(state);

    return true;
}

bool loadCS(ifstream& file, CS& cs) {
    int id, total, working;
    char type;
    string name;

    if (!(file >> id)) return false;
    file.ignore();
    getline(file, name);

    if (!(file >> total >> working >> type)) 
        return false;
    if (id <= 0 || name.empty() || total <= 0) 
        return false;
    if (working < 0 || working > total) 
        return false;

    cs.setId(id);
    cs.setName(name);
    cs.setSquant(total);
    cs.setWsquant(working);
    cs.setType(type);

    return true;
}

//bool loadCount(ifstream& file, string label, int& count) {
//    string text;
//    if (!getline(file, text) || text != label) return false;
//    if (!(file >> count) || count < 0) return false;
//    file.ignore(10000, '\n');
//    return true;
//}

//bool loadPipes(ifstream& file, unordered_map<int, Pipe>& pipes, int count) {
//    for (int i = 0; i < count; i++) {
//        Pipe pipe;
//        if (!loadPipe(file, pipe)) return false;
//        int id = pipe.getId();
//        if (pipes.find(id) != pipes.end()) return false;
//        pipes[id] = pipe;
//    }
//    return true;
//}

//bool loadStations(ifstream& file, unordered_map<int, CS>& stations, int count) {
//    for (int i = 0; i < count; i++) {
//        CS cs{};
//        if (!loadCS(file, cs)) return false;
//        if (stations.find(cs.id) != stations.end()) return false;
//        stations[cs.id] = cs;
//    }
//    return true;
//}

//bool validPipeIDs(const unordered_map<int, Pipe>& pipes, int nextPipeId) {
//    if (maxId < 0 || maxId == numeric_limits<int>::max()) return false;
//    for (const auto& item : pipes) {
//        int id = item.first;
//        if (id < 1 || id > maxId) return false;
//        if (id != item.second.getId()) return false;
//    }
//    return true;
//}
//
//bool validCSIDs(const unordered_map<int, CS>& stations, int nextCSId) {
//    if (maxId < 0 || maxId == numeric_limits<int>::max()) return false;
//    for (const auto& item : stations) {
//        int id = item.first;
//        if (id < 1 || id > maxId) return false;
//        if (id != item.second.getId()) return false;
//    }
//    return true;
//}

//bool loadData(ifstream& file, unordered_map<int, Pipe>& pipes, unordered_map<int, CS>& stations, int& nextPipeId, int& nextCSId) {
//    int pipeCount, stationCount;
//    string label;
//    if (!loadCount(file, "PIPES", pipeCount)) return false;
//    if (!loadPipes(file, pipes, pipeCount)) return false;
//    if (!loadCount(file, "CS", stationCount)) return false;
//    if (!loadStations(file, stations, stationCount)) return false;
//    if (!getline(file, label) || label != "NEXT_PIPE_ID") return false;
//    if (!(file >> nextPipeId)) return false;
//    file.ignore(10000, '\n');
//    if (!getline(file, label) || label != "NEXT_CS_ID") return false;
//    if (!(file >> nextCSId)) return false;
//    return validPipeIDs(pipes, nextPipeId) && validCSIDs(stations, nextCSId);
//}

void Load(unordered_map<int, Pipe>& pipes, unordered_map<int, 
    CS>& stations, int& nextPipeId, int& nextCSId) {
    ifstream file("data.txt");
    if (!file) { 
        cout << "\nfile not found\n"; return; 
    }
    unordered_map<int, Pipe> newPipes;
    unordered_map<int, CS> newStations;
    
    string label;
	int count, maxPipeId, maxCSId;

    if (!(file >> label >> count >> maxPipeId) || label != "PIPES" || count < 0 || maxPipeId<0 ) {
        cout << "\nfile data error\n";
        return;
    }
	for (int i = 0; i < count; i++) {
		Pipe pipe;
		if (!loadPipe(file, pipe) || pipe.getId() > maxPipeId || newPipes.count(pipe.getId()) !=0) {
			cout << "\nfile data error\n";
			return;
		}
		newPipes[pipe.getId()] = pipe;
	}

    if (!(file >> label >> count >> maxCSId) || label != "CS" || count < 0 || maxCSId < 0) {
        cout << "\nfile data error\n";
        return;
    }
    for (int i = 0; i < count; i++) {
        CS cs;
        if (!loadCS(file, cs) || cs.getId() > maxCSId || newStations.count(cs.getId()) != 0) {
            cout << "\nfile data error\n";
            return;
        }
        newStations[cs.getId()] = cs;
    }

    pipes = newPipes;
    stations = newStations;
    nextPipeId = maxPipeId + 1;
    nextCSId = maxCSId + 1;
    cout << "\ndata was loaded\n";
}

void fileMenu(unordered_map<int, Pipe>& pipes, unordered_map<int, 
    CS>& stations, int& nextPipeId, int& nextCSId) {
    cout << "\n1. Save\n";
    cout << "\n2. Load\n";
    cout << "\n0. Back\n";
    int act = inputInt("please, choose: ", 0, 2);

    if (act == 1) Save(pipes, stations, nextPipeId, nextCSId);
    if (act == 2) Load(pipes, stations, nextPipeId, nextCSId);
}
