#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

struct Student {
    string id;
    string name;
    int grade;
    int add_order;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    vector<Student> students;
    unordered_map<string, int> id_to_index;
    unordered_map<string, int> name_to_index;
    int add_counter = 0;

    vector<Student> sorted_by_id;
    vector<Student> sorted_by_grade;
    bool id_sorted_valid = true;
    bool grade_sorted_valid = true;

    int cmd;
    while (cin >> cmd) {
        if (cmd == 1) {
            string id, name;
            int grade;
            cin >> id >> name >> grade;
            if (id_to_index.count(id)) {
                cout << "FAILED\n";
            } else {
                students.push_back({id, name, grade, add_counter});
                id_to_index[id] = students.size() - 1;
                name_to_index[name] = students.size() - 1;
                add_counter++;
                id_sorted_valid = false;
                grade_sorted_valid = false;
                cout << "SUCCESS\n";
            }
        } else if (cmd == 2) {
            for (const auto& s : students) {
                cout << s.id << " " << s.name << " " << s.grade << "\n";
            }
        } else if (cmd == 3) {
            string id;
            cin >> id;
            int idx = id_to_index[id];
            cout << students[idx].id << " " << students[idx].name << " " << students[idx].grade << "\n";
        } else if (cmd == 4) {
            string name;
            cin >> name;
            int idx = name_to_index[name];
            cout << students[idx].id << " " << students[idx].name << " " << students[idx].grade << "\n";
        } else if (cmd == 5) {
            if (!id_sorted_valid) {
                sorted_by_id = students;
                sort(sorted_by_id.begin(), sorted_by_id.end(), [](const Student& a, const Student& b) {
                    return a.id < b.id;
                });
                id_sorted_valid = true;
            }
            for (const auto& s : sorted_by_id) {
                cout << s.id << " " << s.name << " " << s.grade << "\n";
            }
        } else if (cmd == 6) {
            if (!grade_sorted_valid) {
                sorted_by_grade = students;
                sort(sorted_by_grade.begin(), sorted_by_grade.end(), [](const Student& a, const Student& b) {
                    if (a.grade != b.grade) {
                        return a.grade > b.grade;
                    }
                    return a.add_order < b.add_order;
                });
                grade_sorted_valid = true;
            }
            for (const auto& s : sorted_by_grade) {
                cout << s.id << " " << s.name << " " << s.grade << "\n";
            }
        } else if (cmd == 7) {
            cout << "END\n";
            break;
        }
    }

    return 0;
}