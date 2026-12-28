#include <array>
#include <iostream>
#include <string>
#include <vector>

struct Discipline {
    std::string name;
    int grade;
};

struct Student {
    std::string fullName;
    std::array<Discipline, 4> exams;
};

int main() {
    int n;
    std::cout << "Количество студентов: ";
    if (!(std::cin >> n) || n < 0) return 1;
    std::vector<Student> group(n);
    for (auto& student : group) {
        std::cout << "ФИО: ";
        if (!std::getline(std::cin >> std::ws, student.fullName)) return 1;
        for (auto& exam : student.exams) {
            std::cout << "Название дисциплины, затем оценка на отдельной строке:\n";
            if (!std::getline(std::cin >> std::ws, exam.name)
                || !(std::cin >> exam.grade) || exam.grade < 2 || exam.grade > 5) return 1;
        }
    }

    int count = 0;
    for (const auto& student : group) {
        double total = 0;
        for (const auto& exam : student.exams) total += exam.grade;
        double average = total / student.exams.size();
        if (average >= 4 && average <= 5) ++count;
    }
    std::cout << "Количество студентов со средним баллом от 4 до 5: " << count << '\n';
}
