#include <bits/stdc++.h>
using namespace std;

struct Student {
    string id; // 9-digit string
    string name; // 1..19 ascii letters (assumed)
    int score; // 0..100
    int add_index; // insertion order for stability
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Student> students;
    unordered_set<string> id_set;
    id_set.reserve(16384);
    unordered_map<string, size_t> id_index;
    unordered_map<string, size_t> name_index;
    id_index.reserve(16384);
    name_index.reserve(16384);

    string line;
    int add_cnt = 0;

    auto print_student = [](const Student &s) {
        cout << s.id << ' ' << s.name << ' ' << s.score << '\n';
    };

    // Process input line by line until EOF
    while (true) {
        int cmd;
        if (!(cin >> cmd)) break;
        if (cmd == 1) {
            string id, name; int score;
            cin >> id >> name >> score;
            if (id_set.find(id) != id_set.end()) {
                cout << "FAILED\n";
                continue;
            }
            Student s{ id, name, score, add_cnt++ };
            id_set.insert(id);
            id_index[id] = students.size();
            name_index[name] = students.size();
            students.push_back(std::move(s));
            cout << "SUCCESS\n";
        } else if (cmd == 2) {
            if (!students.empty()) {
                for (const auto &s : students) print_student(s);
            }
        } else if (cmd == 3) {
            string id; cin >> id;
            size_t pos = id_index[id];
            print_student(students[pos]);
        } else if (cmd == 4) {
            string name; cin >> name;
            size_t pos = name_index[name];
            print_student(students[pos]);
        } else if (cmd == 5) {
            if (!students.empty()) {
                vector<int> idx(students.size());
                iota(idx.begin(), idx.end(), 0);
                stable_sort(idx.begin(), idx.end(), [&](int a, int b){
                    return students[a].id < students[b].id;
                });
                for (int i : idx) print_student(students[i]);
            }
        } else if (cmd == 6) {
            if (!students.empty()) {
                vector<int> idx(students.size());
                iota(idx.begin(), idx.end(), 0);
                stable_sort(idx.begin(), idx.end(), [&](int a, int b){
                    if (students[a].score != students[b].score)
                        return students[a].score > students[b].score; // desc
                    return students[a].add_index < students[b].add_index; // stability by add order
                });
                for (int i : idx) print_student(students[i]);
            }
        } else if (cmd == 7) {
            cout << "END\n";
            break;
        } else {
            // Unknown command: ignore rest of line safely (should not occur)
            string rest;
            getline(cin, rest);
        }
    }
    return 0;
}

