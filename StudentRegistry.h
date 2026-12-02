#ifndef STUDENT_REGISTRY_H
#define STUDENT_REGISTRY_H

#include "student.h"

class StudentRegistry
{
private:
    static StudentRegistry* instance;
    student* students;
    int capacity;
    int count;
    int magicNumber;

    StudentRegistry();
    StudentRegistry(const StudentRegistry&);
    StudentRegistry& operator=(const StudentRegistry&);
    void grow();

public:
    static StudentRegistry* getInstance();
    ~StudentRegistry();

    void addStudent(const student& s);
    void addStudentInteractive();
    void removeStudent(int index);
    void printAll() const;
    void filterByFaculty(const std::string& faculty) const;
    void filterByScore(double minScore) const;
    void sortBy(int field, bool ascending = true);

    int getCount() const;
    student* raw() { return students; }
};

#endif