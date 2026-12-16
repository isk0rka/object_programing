#include "../src/app/registry.h"
#include "../src/infrastructure/console.h"
#include "../src/model/schoolchild.h"
#include "../src/model/student.h"

#include <cassert>
#include <iostream>
#include <new>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>

class failing_schoolchild : public schoolchild {
public:
    static inline int live = 0;
    static inline bool fail = false;

    failing_schoolchild() { ++live; }
    failing_schoolchild(const failing_schoolchild& value) : schoolchild(value) { ++live; }
    failing_schoolchild(failing_schoolchild&& value) noexcept : schoolchild(std::move(value)) { ++live; }
    failing_schoolchild& operator=(const failing_schoolchild&) = default;
    failing_schoolchild& operator=(failing_schoolchild&&) noexcept = default;
    ~failing_schoolchild() override { --live; }

    learner* clone() const override {
        if (fail) {
            throw std::bad_alloc();
        }
        return new failing_schoolchild(*this);
    }
};

template <typename exception, typename operation>
void expect_error(operation operation_to_test) {
    bool caught = false;
    try {
        operation_to_test();
    } catch (const exception&) {
        caught = true;
    }
    assert(caught);
}

static void test_polymorphism() {
    schoolchild child("А", 12, "Школа", 6);
    student adult("Б", 21, "Университет", 3);
    const learner& first = child;
    const learner& second = adult;
    assert(first.get_kind() == learner_kind::schoolchild);
    assert(second.get_kind() == learner_kind::student);
    assert(first.get_institution() == "Школа");
    assert(second.get_level() == 3);
    learner* copy = adult.clone();
    assert(copy->get_kind() == learner_kind::student);
    assert(copy->get_age() == 21);
    assert(copy != &adult);
    delete copy;

    schoolchild copied(child);
    schoolchild assigned;
    assigned = copied;
    schoolchild moved(std::move(copied));
    schoolchild move_assigned;
    move_assigned = std::move(assigned);
    assert(moved.get_age() == move_assigned.get_age());

    student student_copy(adult);
    student student_assigned;
    student_assigned = student_copy;
    student student_moved(std::move(student_copy));
    student student_move_assigned;
    student_move_assigned = std::move(student_assigned);
    assert(student_moved.get_age() == student_move_assigned.get_age());
}

static void test_collection() {
    registry data;
    data.add(student("Первый", 21, "МарГУ", 4));
    data.add(schoolchild("Второй", 13, "Школа", 7));
    data.add(student("Третий", 21, "МарГУ", 2));
    data.add(schoolchild("Четвёртый", 9, "Школа", 3));
    assert(data.count(learner_kind::student) == 2);
    assert(data.count(learner_kind::schoolchild) == 2);
    data.sort_by_age();
    assert(data.get(0).get_name() == "Четвёртый");
    assert(data.get(1).get_name() == "Второй");
    assert(data.get(2).get_name() == "Первый");
    assert(data.get(3).get_name() == "Третий");
    const learner* before = &data.get(2);
    data.sort_by_age();
    assert(before == &data.get(2));

    registry copied(data);
    assert(&copied.get(0) != &data.get(0));
    assert(copied.get(0).get_name() == data.get(0).get_name());
    registry assigned;
    assigned.add(student());
    assigned = data;
    registry& self = assigned;
    assigned = self;
    assert(assigned.get_size() == 4);
    registry moved(std::move(copied));
    assert(copied.get_size() == 0 && moved.get_size() == 4);
    registry destination;
    destination.add(schoolchild());
    destination = std::move(moved);
    assert(moved.get_size() == 0 && destination.get_size() == 4);
    registry& same_destination = destination;
    destination = std::move(same_destination);
    assert(destination.get_size() == 4);
    destination.remove(0);
    assert(destination.get_size() == 3 && data.get_size() == 4);
    expect_error<std::out_of_range>([&] { destination.remove(9); });
    expect_error<std::out_of_range>([&] { destination.get(9); });

    for (int i = 0; i < 1500; ++i) {
        data.add(student("Новый", i % 100 + 1, "МарГУ", 1));
    }
    assert(data.get_size() == 1504);
    data.sort_by_age();
    for (std::size_t i = 1; i < data.get_size(); ++i) {
        assert(data.get(i - 1).get_age() <= data.get(i).get_age());
    }
    while (data.get_size() != 0) {
        data.remove(data.get_size() - 1);
    }
    data.add(schoolchild());
    assert(data.get_size() == 1);
}

static void test_exception_safety() {
    failing_schoolchild child;
    registry source;
    source.add(schoolchild());
    source.add(child);
    assert(failing_schoolchild::live == 2);
    registry target;
    target.add(student());
    failing_schoolchild::fail = true;
    expect_error<std::bad_alloc>([&] { registry failed(source); });
    expect_error<std::bad_alloc>([&] { target = source; });
    expect_error<std::bad_alloc>([&] { target.add(child); });
    assert(source.get_size() == 2 && target.get_size() == 1);
    assert(failing_schoolchild::live == 2);
    failing_schoolchild::fail = false;
}

static void test_validation() {
    expect_error<std::invalid_argument>([] { schoolchild("", 12, "Школа", 5); });
    expect_error<std::invalid_argument>([] { schoolchild("Имя", 12, "", 5); });
    expect_error<std::invalid_argument>([] { schoolchild("Имя", 0, "Школа", 5); });
    expect_error<std::invalid_argument>([] { schoolchild("Имя", 12, "Школа", 12); });
    expect_error<std::invalid_argument>([] { student("Имя", 12, "Вуз", 0); });
    expect_error<std::invalid_argument>([] { student("Имя", 121, "Вуз", 2); });
    expect_error<std::invalid_argument>([] { student("Имя", 18, std::string(1, '\0'), 2); });
}

static void test_console() {
    registry data;
    std::istringstream input("1\nИванов Иван\n14\nШкола № 7\n8\n2\nПетров Пётр\n19\nМарГУ\n1\n3\n4\n5\n6\n7\n1\n3\n1\n \n0\n");
    std::ostringstream output;
    console interface(data, input, output);
    interface.run();
    assert(data.get_size() == 1);
    assert(data.get(0).get_kind() == learner_kind::student);
    assert(output.str().find("Школьник") != std::string::npos);
    assert(output.str().find("Студент") != std::string::npos);
    assert(output.str().find("отсортирован") != std::string::npos);
    assert(output.str().find("Ошибка ввода") != std::string::npos);
    assert(output.str().find("завершена") != std::string::npos);

    std::istringstream incomplete("1\n");
    std::ostringstream other_output;
    console other(data, incomplete, other_output);
    other.run();
    assert(data.get_size() == 1);
    assert(other_output.str().find("Операция отменена") != std::string::npos);
}

int main() {
    static_assert(std::is_abstract_v<learner>);
    static_assert(std::has_virtual_destructor_v<learner>);
    static_assert(!std::is_copy_constructible_v<console>);
    test_polymorphism();
    test_collection();
    test_exception_safety();
    test_validation();
    test_console();
    assert(failing_schoolchild::live == 0);
    std::cout << "PASS: polymorphism, stable sorting, dynamic array, Rule of Five, exception safety, input\n";
}
