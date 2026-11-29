// lab1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#include <iostream>
#include <fstream>
#include <unordered_map>
#include "Pipe.h"
#include "CS.h"
#include "Input.h"
#include "FileO.h"
#include <chrono>
#include <format>

using namespace std;
using namespace chrono;

int main()
{
    string time = format("{:%d_%m_%Y %H_%M_%OS}", system_clock::now());
    ofstream logfile("log_" + time + ".txt");
    redirect_output_wrapper cerr_out(cerr);

    if (logfile)
        cerr_out.redirect(logfile);
    else
        cout << "log file error\n";

    unordered_map<int, Pipe> pipes;
    unordered_map<int, CS> stations;

    int nextPipeId = 1;
    int nextCSId = 1;
    int mem;
    while (true) {
        cout << "\n\nHello, user<3! please, choose: " << endl;
        cout << "1. Add a pipe" << endl;
        cout << "2. Add a compression station (CS)" << endl;
        cout << "3. View all" << endl;
        cout << "4. action: pipe" << endl;
        cout << "5. action: compression station" << endl;
        cout << "6. Save/load" << endl;
        cout << "0. Exit" << endl;

        mem = inputInt("please, choose: ", 0, 6);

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
            stationMenu(stations);
            break;
        case 6:
            fileMenu(pipes, stations, nextPipeId, nextCSId);
            break;
        case 0:
            return 0;
        }
    }
}

