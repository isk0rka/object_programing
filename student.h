#ifndef STUDENT_H
#define STUDENT_H

#include <string>

class student
{
private:
    std::string name   = "Иванов";
    std::string fam    = "Иван";
    std::string father = "Иванович";
    std::string faculty = "ФМФ";
    std::string specif  = "математика";
    std::string groop   = "1 группа";
    double score = 3.0;
public:
    static int totalCreated;

    student();
    student(const std::string& name, const std::string& fam, const std::string& father,
            const std::string& faculty, const std::string& specif,
            const std::string& groop, double score);
    student(const student& other);
    ~student();

    void set_name(const std::string& n);
    void set_father(const std::string& f);
    void set_faculty(const std::string& f);
    void set_specif(const std::string& s);
    void set_groop(const std::string& g);
    void set_score(double s);

    void get_info() const;

    std::string get_name() const;
    std::string get_fam() const;
    std::string get_father() const;
    std::string get_faculty() const;
    std::string get_specif() const;
    std::string get_groop() const;
    double get_score() const;

    bool lessByName(const student& o) const;
    bool lessByFam(const student& o) const;
    bool lessByFaculty(const student& o) const;
    bool lessByScore(const student& o) const;
};

#endif