#pragma once
#include <string>
#include <unordered_map>

class Pipe {
    int id = 0;
    std::string name;
    double len = 0;
    int d = 0;
    bool statePipe = false;
    int from = 0;
    int to = 0;
    int inputDiameter();
public:
    void view() const;
    Pipe() = default;
    int getId() const { return id; }
    std::string getName() const { return name; }
    double getLen() const { return len; }
    int getD() const { return d; }
    bool getStatePipe() const { return statePipe; }
    int getFrom() const { return from; }
    int getTo() const { return to; }
    void setId(int value) { id = value; }
    void setName(std::string value) { name = value; }
    void setLen(double value) { len = value; }
    void setD(int value) { d = value; }
    void setStatePipe(bool value) { statePipe = value; }
    void setFrom(int value) { from = value; }
    void setTo(int value) { to = value; }
};

void addNewPipe(std::unordered_map <int, Pipe>& pipes, int& nextId, int diameter = 0);
void viewPipes(const std::unordered_map <int, Pipe>& pipes);
void pipeMenu(std::unordered_map <int, Pipe>& pipes);
int inputDiameter();

