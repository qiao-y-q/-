#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ========== 学生类 ==========
class Student {
private:
    int id;           // 学号
    string name;      // 姓名
    int score;        // 成绩

public:
    // 构造函数
    Student(int i, string n, int s) : id(i), name(n), score(s) {}

    // 获取信息（只读，不修改）
    int getId() const { return id; }
    string getName() const { return name; }
    int getScore() const { return score; }

    // 修改信息
    void setName(string n) { name = n; }
    void setScore(int s) { score = s; }

    // 显示学生信息
    void show() const {
        cout << "学号：" << id << " | 姓名：" << name << " | 成绩：" << score << endl;
    }
};

// ========== 学生管理系统 ==========
class StudentManager {
private:
    vector<Student> students;   // 存放所有学生
    int nextId;                 // 下一个可用学号

public:
    StudentManager() : nextId(1) {}

    // 添加学生
    void addStudent(string name, int score) {
        students.push_back(Student(nextId, name, score));
        cout << "添加成功！学号为：" << nextId << endl;
        nextId++;
    }

    // 显示所有学生
    void showAll() const {
        if (students.empty()) {
            cout << "当前没有学生信息。" << endl;
            return;
        }
        cout << "\n========== 学生列表 ==========" << endl;
        for (const auto& s : students) {
            s.show();
        }
        cout << "================================" << endl;
    }

    // 按学号查找
    void findById(int id) const {
        for (const auto& s : students) {
            if (s.getId() == id) {
                cout << "找到学生：" << endl;
                s.show();
                return;
            }
        }
        cout << "未找到学号为 " << id << " 的学生。" << endl;
    }

    // 按学号删除
    void deleteById(int id) {
        for (auto it = students.begin(); it != students.end(); ++it) {
            if (it->getId() == id) {
                students.erase(it);
                cout << "删除成功！" << endl;
                return;
            }
        }
        cout << "未找到学号为 " << id << " 的学生。" << endl;
    }

    // 按学号修改成绩
    void updateScore(int id, int newScore) {
        for (auto& s : students) {
            if (s.getId() == id) {
                s.setScore(newScore);
                cout << "修改成功！" << endl;
                return;
            }
        }
        cout << "未找到学号为 " << id << " 的学生。" << endl;
    }
};

// ========== 主界面 ==========
int main() {
    StudentManager manager;
    int choice;

    cout << "========== 学生管理系统 ==========" << endl;

    while (true) {
        cout << "\n请选择操作：" << endl;
        cout << "1. 添加学生" << endl;
        cout << "2. 显示所有学生" << endl;
        cout << "3. 按学号查找" << endl;
        cout << "4. 按学号删除" << endl;
        cout << "5. 按学号修改成绩" << endl;
        cout << "0. 退出系统" << endl;
        cout << "请输入：";
        cin >> choice;

        if (choice == 0) {
            cout << "感谢使用，再见！" << endl;
            break;
        }

        switch (choice) {
        case 1: {
            string name;
            int score;
            cout << "请输入姓名：";
            cin >> name;
            cout << "请输入成绩：";
            cin >> score;
            manager.addStudent(name, score);
            break;
        }
        case 2:
            manager.showAll();
            break;
        case 3: {
            int id;
            cout << "请输入学号：";
            cin >> id;
            manager.findById(id);
            break;
        }
        case 4: {
            int id;
            cout << "请输入学号：";
            cin >> id;
            manager.deleteById(id);
            break;
        }
        case 5: {
            int id, score;
            cout << "请输入学号：";
            cin >> id;
            cout << "请输入新成绩：";
            cin >> score;
            manager.updateScore(id, score);
            break;
        }
        default:
            cout << "无效输入，请重新选择。" << endl;
        }
    }

    return 0;
}