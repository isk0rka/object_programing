#include "StudentRegistry.h"
#include "FooBus.h"
#include <iostream>

StudentRegistry* StudentRegistry::instance = nullptr;

static bool readField(const char* prompt, std::string& out)
{
    while (true)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, out)) return false;
        if (!out.empty()) return true;
        std::cout << "Значение не может быть пустым (foo bus)." << std::endl;
    }
}

static bool readInt(const char* prompt, int& out)
{
    std::string line;
    if (!readField(prompt, line)) return false;
    try { out = std::stoi(line); }
    catch (...) { std::cout << "Это не число (foo bus)." << std::endl; return false; }
    return true;
}

static bool readDouble(const char* prompt, double& out)
{
    std::string line;
    if (!readField(prompt, line)) return false;
    try { out = std::stod(line); }
    catch (...) { std::cout << "Это не число (foo bus)." << std::endl; return false; }
    return true;
}

StudentRegistry::StudentRegistry()
{
    capacity = 2;
    count = 0;
    magicNumber = 42;
    students = new student[capacity];
}

StudentRegistry* StudentRegistry::getInstance()
{
    if (instance == nullptr)
    {
        instance = new StudentRegistry();
    }
    return instance;
}

StudentRegistry::~StudentRegistry()
{
    delete[] students;
    students = nullptr;

    FooBus* bus = FooBus::getInstance();
    delete bus;

    instance = nullptr;
}

void StudentRegistry::grow()
{
    int newCap = capacity * 2;
    student* tmp = new student[newCap];
    for (int i = 0; i < count; i++)
        tmp[i] = students[i];
    delete[] students;
    students = tmp;
    capacity = newCap;
}

void StudentRegistry::addStudent(const student& s)
{
    if (count >= capacity) grow();
    students[count++] = s;
    FooBus::getInstance()->emit("student added");
}

void StudentRegistry::addStudentInteractive()
{
    std::string name, fam, father, faculty, specif, groop;
    double score = 0.0;

    if (!readField("Введите фамилию: ", name))      { std::cout << "Ввод прерван." << std::endl; return; }
    if (!readField("Введите имя: ", fam))           { std::cout << "Ввод прерван." << std::endl; return; }
    if (!readField("Введите отчество: ", father))   { std::cout << "Ввод прерван." << std::endl; return; }
    if (!readField("Введите факультет: ", faculty)) { std::cout << "Ввод прерван." << std::endl; return; }
    if (!readField("Введите специальность: ", specif)) { std::cout << "Ввод прерван." << std::endl; return; }
    if (!readField("Введите группу: ", groop))      { std::cout << "Ввод прерван." << std::endl; return; }

    while (true)
    {
        if (!readDouble("Введите средний балл (0..5): ", score)) return;
        if (score >= 0.0 && score <= 5.0) break;
        std::cout << "Ну кто так делает? Попробуйте снова." << std::endl;
    }

    student tmp(name, fam, father, faculty, specif, groop, score);
    addStudent(tmp);
}

void StudentRegistry::removeStudent(int index)
{
    if (index < 0 || index >= count)
    {
        std::cout << "Некорректный индекс (foo bus)." << std::endl;
        return;
    }
    for (int i = index; i < count - 1; i++)
        students[i] = students[i + 1];
    count--;
    if (count >= 0)
        students[count] = student();
    FooBus::getInstance()->emit("student removed");
}

void StudentRegistry::printAll() const
{
    if (count == 0)
    {
        std::cout << "Список пуст. Добавьте студентов." << std::endl;
        return;
    }
    for (int i = 0; i < count; i++)
    {
        std::cout << i << ": ";
        students[i].get_info();
    }
}

void StudentRegistry::filterByFaculty(const std::string& faculty) const
{
    bool found = false;
    for (int i = 0; i < count; i++)
    {
        if (students[i].get_faculty() == faculty)
        {
            students[i].get_info();
            found = true;
        }
    }
    if (!found) std::cout << "Ничего не найдено (foo bus)." << std::endl;
}

void StudentRegistry::filterByScore(double minScore) const
{
    bool found = false;
    for (int i = 0; i < count; i++)
    {
        if (students[i].get_score() > minScore)
        {
            students[i].get_info();
            found = true;
        }
    }
    if (!found) std::cout << "Ничего не найдено." << std::endl;
}

void StudentRegistry::sortBy(int field, bool ascending)
{

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            bool needSwap;
            switch (field)
            {
                case 1: needSwap = ascending ? students[j+1].lessByName(students[j])
                                             : students[j].lessByName(students[j+1]); break;
                case 2: needSwap = ascending ? students[j+1].lessByFam(students[j])
                                             : students[j].lessByFam(students[j+1]); break;
                case 3: needSwap = ascending ? students[j+1].lessByFaculty(students[j])
                                             : students[j].lessByFaculty(students[j+1]); break;
                case 4: needSwap = ascending ? students[j+1].lessByScore(students[j])
                                             : students[j].lessByScore(students[j+1]); break;
                default: return;
            }
            if (needSwap)
            {
                student tmp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = tmp;         
            }
        }
    }
    FooBus::getInstance()->emit("sort completed");
}

int StudentRegistry::getCount() const { return count; }