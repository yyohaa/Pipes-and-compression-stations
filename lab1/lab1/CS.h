#pragma once
#include <string>
#include <unordered_map>
#include "Pipe.h"

class CS {
    int id = 0;
    std::string name;
    int squant = 0;
    int wsquant = 0;
    char type = '\0';
public:
    void view() const;
    CS() = default;
    int getId() const { return id; }
    std::string getName() const { return name; }
    int getSquant() const { return squant; }
    int getWsquant() const { return wsquant; }
    char getType() const { return type; }
    void setId(int value) { id = value; }
    void setName(std::string value) { name = value; }
    void setSquant(int value) { squant = value; }
    void setWsquant(int value) { wsquant = value; }
    void setType(char value) { type = value; }
};

void addNewCS(std::unordered_map<int, CS>& stations, int& nextId);
void viewStations(const std::unordered_map<int, CS>& stations);
void stationMenu(std::unordered_map<int, CS>& stations, std::unordered_map<int, Pipe>& pipes);
