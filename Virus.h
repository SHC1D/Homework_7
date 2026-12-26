#pragma once
#include <string>

class VirusException {
private:
    std::string message;
public:
    VirusException(const std::string& msg) : message(msg) {}
    std::string getMessage() const { return message; }
};

class Virus {
protected:
    std::string* name;
    int* contagiousness;
    double* harmfulness;
    double* sizeGb;

public:
    Virus();
    virtual ~Virus();

    virtual void showInfo() = 0;
};

class Trojan : public Virus {
protected:
    std::string* targetData;

public:
    Trojan();
    ~Trojan() override;

    void showInfo() override;
};

class Ransomware : public Trojan {
private:
    int* ransomAmount;

public:
    Ransomware();
    ~Ransomware() override;

    void showInfo() override;
    void setRansomAmount(int amount);
};

class Computer {
private:
    std::string* ownerName;
    Virus* infectedBy;

public:
    Computer(std::string owner, Virus* v);
    ~Computer();

    void checkSystem();
    void hackRansom(int newAmount);

    static Computer* createComputer(std::string owner, Virus* v);
};