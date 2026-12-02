#include "FooBus.h"
#include <iostream>

FooBus* FooBus::instance = nullptr;

FooBus::FooBus() {}
FooBus::FooBus(const FooBus&) {}
FooBus& FooBus::operator=(const FooBus&) { return *this; }

FooBus* FooBus::getInstance()
{
    if (instance == nullptr) instance = new FooBus();
    return instance;
}

void FooBus::emit(const char* msg)
{
    std::cout << "[FooBus] " << msg << std::endl;
}

FooBus::~FooBus() { instance = nullptr; }