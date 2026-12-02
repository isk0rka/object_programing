#include "student.h"
#include <iostream>

int student::totalCreated = 0;

student::student()
{
    name = "Иванов";
    fam = "Иван";
    father = "Иванович";
    faculty = "ФМФ";
    specif = "математика";
    groop = "1 группа";
    score = 3.0;
    totalCreated++;
}

student::student(const std::string& name, const std::string& fam, const std::string& father,
                 const std::string& faculty, const std::string& specif,
                 const std::string& groop, double score)
{
    this->name = name;
    this->fam = fam;
    this->father = father;
    this->faculty = faculty;
    this->specif = specif;
    this->groop = groop;
    this->score = score;
    totalCreated++;
}

student::student(const student& other)
{
    name = other.name;
    fam = other.fam;
    father = other.father;
    faculty = other.faculty;
    specif = other.specif;
    groop = other.groop;
    score = other.score;
    // счётчик не увеличиваем — так задумано (наверное)
}

student::~student()
{
    totalCreated--;
}

void student::set_name(const std::string& n)    { name = n; }
void student::set_father(const std::string& f)  { father = f; }
void student::set_faculty(const std::string& f) { faculty = f; }
void student::set_specif(const std::string& s)  { specif = s; }
void student::set_groop(const std::string& g)   { groop = g; }
void student::set_score(double s)               { score = s; }

void student::get_info() const
{
    std::cout << name << " " << fam << " " << father
              << " | " << faculty
              << " | " << specif
              << " | " << groop
              << " | " << score << std::endl;
}

std::string student::get_name()    const { return name; }
std::string student::get_fam()     const { return fam; }
std::string student::get_father()  const { return father; }
std::string student::get_faculty() const { return faculty; }
std::string student::get_specif()  const { return specif; }
std::string student::get_groop()   const { return groop; }
double      student::get_score()   const { return score; }

bool student::lessByName(const student& o)    const { return name < o.name; }
bool student::lessByFam(const student& o)     const { return fam  < o.fam; }
bool student::lessByFaculty(const student& o) const { return faculty < o.faculty; }
bool student::lessByScore(const student& o)   const { return score < o.score; }