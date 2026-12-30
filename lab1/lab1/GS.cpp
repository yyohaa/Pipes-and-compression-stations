#include "GS.h"
#include <iostream>
#include <fstream>
#include <unordered_map>
#include "Pipe.h"
#include "CS.h"
#include "Input.h"
#include "FileO.h"
#include <chrono>
#include <format>
#include <queue>

using namespace std;
using namespace chrono;

int GS::findFreePipe(int diameter) const {
    for (const auto& item : pipes) {
        const Pipe& p = item.second;

        if (p.getD() == diameter && p.getFrom() == 0 && !p.getStatePipe())
            return item.first;
    }
    return 0;
}

void GS::connect() {
    int from = plusInt("enter input CS ID: ");
    int to = plusInt("enter output CS ID: ");
    if (!stations.count(from) || !stations.count(to) || from == to) {
        cout << "wrong CS ID\n";
        return;
    }
    int diameter = inputDiameter();
    if (diameter == 0) return;
    int id = findFreePipe(diameter);
    if (id == 0) {
        id = nextPipeId;
        addNewPipe(pipes, nextPipeId, diameter);
    }
    pipes[id].setFrom(from);
    pipes[id].setTo(to);
    cout << "pipe " << id << ": " << from << " -> " << to << endl;
}

void GS::disconnect() {
    int id = plusInt("enter pipe ID: ");
    if (pipes.count(id) == 0) {
        cout << "pipe not found\n";
        return;
    }
    pipes[id].setFrom(0);
    pipes[id].setTo(0);
    cout << "pipe disconnected\n";
}

void GS::viewNetwork() const {
    bool found =false;
    for (const auto& item : pipes) {
        const Pipe& p = item.second;
        if (p.getFrom() != 0) {
            cout << "Pipe " << p.getId() << ": "
                << p.getFrom() << " -> "
                << p.getTo() << endl;
        }
    }
    if (!found) cout << "no connections\n";
}

vector<vector<int>> GS::buildGraph(vector<int>& ids) const {
    unordered_map<int, int> index;

    for (const auto& item : stations) {
        index[item.first] = (int)ids.size();
        ids.push_back(item.first);
    }

    vector<vector<int>> graph(ids.size());

    for (const auto& item : pipes) {
        const Pipe& p = item.second;
        if (p.getFrom() != 0)
            graph[index.at(p.getFrom())].push_back(index.at(p.getTo()));
    }
    return graph;
}

vector<int> GS::sortGraph(const vector<vector<int>>& graph) const {
    int n = (int)graph.size();
    vector<int> degree(n, 0);
    vector<int> result;
    queue<int> q;

    for (const auto& neighbors : graph)
        for (int to : neighbors)
            degree[to]++;

    for (int i = 0; i < n; i++)
        if (degree[i] == 0) q.push(i);

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        result.push_back(v);

        for (int to : graph[v]) {
            degree[to]--;
            if (degree[to] == 0) q.push(to);
        }
    }

    return result;
}

void GS::topologicalSort() const {
    if (stations.empty()) {
        cout << "no stations added\n";
        return;
    }

    vector<int> ids;
    vector<vector<int>> graph = buildGraph(ids);
    vector<int> result = sortGraph(graph);

    if (result.size() != ids.size()) {
        cout << "graph contains a cycle\n";
        return;
    }

    cout << "topological order: ";
    for (int i : result)
        cout << ids[i] << " ";
    cout << endl;
}

void GS::menu()
{
    string time = format("{:%d_%m_%Y %H_%M_%OS}", system_clock::now());
    ofstream logfile("log_" + time + ".txt");
    redirect_output_wrapper cerr_out(cerr);

    if (logfile)
        cerr_out.redirect(logfile);
    else
        cout << "log file error\n";

    int mem;
    while (true) {
        cout << "\n\nHello, user<3! please, choose: " << endl;
        cout << "1. Add a pipe" << endl;
        cout << "2. Add a compression station (CS)" << endl;
        cout << "3. View all" << endl;
        cout << "4. action: pipe" << endl;
        cout << "5. action: compression station" << endl;
        cout << "6. Save/load" << endl;
        cout << "7. Connect stations\n";
        cout << "8. Disconnect pipe" << endl;
        cout << "9. View network" << endl;
        cout << "10. Topological sort" << endl;
        cout << "0. Exit" << endl;

        mem = inputInt("please, choose: ", 0, 10);

        switch (mem) {
        case 1:
            addNewPipe(pipes, nextPipeId);
            break;
        case 2:
            addNewCS(stations, nextCSId);
            break;
        case 3:
            viewPipes(pipes);
            viewStations(stations);
            break;
        case 4:
            pipeMenu(pipes);
            break;
        case 5:
            stationMenu(stations, pipes);
            break;
        case 6:
            fileMenu(pipes, stations, nextPipeId, nextCSId);
            break;
        case 7:
            connect();
            break;
        case 8:
            disconnect();
            break;
        case 9:
            viewNetwork();
            break;
        case 10:
            topologicalSort();
            break;
        case 0:
            return;
        }
    }
}

