#include <iostream>
#include <vector>
#include <string>
#include <algorithm>  
#include <limits>   

class Student {
private:
    long long id;
    std::string name;
    int score;

public:
    Student(long long id, const std::string& name, int score)
        : id(id), name(name), score(score) {
    }

    // Getter
    long long getId() const { return id; }
    const std::string& getName() const { return name; }
    int getScore() const { return score; }

    // Setter
    void setId(long long newId) { id = newId; }
    void setName(const std::string& newName) { name = newName; }
    void setScore(int newScore) { score = newScore; }

    // show
    void show() const {
        std::cout << id << "\t" << name << "\t" << score << "分\n";
    }
};

// 函数前向声明
void addStudent(std::vector<Student>& students);
void deleteStudent(std::vector<Student>& students);
void modifyStudent(std::vector<Student>& students);
void displayStudents(const std::vector<Student>& students);
void sortStudents(std::vector<Student>& students);
void clearInputBuffer();
void menu();
template<typename T>
T getValidInput(const std::string& prompt);
std::string getLineInput(const std::string& prompt);
template<typename Container, typename Value, typename Getter>
auto searchBy(Container& cont, Value& target, Getter getter);

// 菜单显示
void menu() {
    std::cout << "\n****************************************\n";
    std::cout << "************学生成绩管理系统************\n";
    std::cout << "****************************************\n";
    std::cout << "1. 增加学生信息\n";
    std::cout << "2. 删除学生信息\n";
    std::cout << "3. 修改学生信息\n";
    std::cout << "4. 显示所有学生\n";
    std::cout << "5. 排序学生信息\n";
    std::cout << "6. 退出\n";
    std::cout << "****************************************\n";
}

// 主操作循环
void operate(std::vector<Student>& students) {
    while (true) {
        menu();
        int opt = getValidInput<int>("请选择操作（1-6）：");
        switch (opt) {
        case 1: addStudent(students); break;
        case 2: deleteStudent(students); break;
        case 3: modifyStudent(students); break;
        case 4: displayStudents(students); break;
        case 5: sortStudents(students); break;
        case 6:
            std::cout << "感谢使用！\n";
            return;
        default:
            std::cout << "无效选项，请重新输入！\n";
            break;
        }
    }
}

// ---------- 功能实现 ----------

// 读取字符串（包含空格）
std::string getLineInput(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

// 查找函数
template<typename Container, typename Value, typename Getter>
auto searchBy(Container& cont, Value& target, Getter getter) {
    return std::find_if(cont.begin(), cont.end(),
        [&target, getter](const auto& elem) {
            return (elem.*getter)() == target;
        });
}

void addStudent(std::vector<Student>& students) {
    long long id = getValidInput<long long>("输入学号：");
    std::string name = getLineInput("输入姓名：");  // 允许空格
    int score = getValidInput<int>("输入分数：");

    students.emplace_back(id, name, score);  
    std::cout << "添加成功！\n";
}

void deleteStudent(std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "当前无学生信息！\n";
        return;
    }

    std::cout << "删除方式：1.按学号  2.按姓名\n";
    int choice = getValidInput<int>("请选择：");

    if (choice == 1) {
        long long id = getValidInput<long long>("输入要删除的学号：");
        auto it = searchBy(students, id, &Student::getId);
        if (it != students.end()) {
            students.erase(it);
            std::cout << "删除成功！\n";
        }
        else {
            std::cout << "未找到该学号的学生！\n";
        }
    }
    else if (choice == 2) {
        std::string name = getLineInput("输入要删除的姓名：");
        auto it = searchBy(students, name, &Student::getName);
        if (it != students.end()) {
            students.erase(it);
            std::cout << "删除成功！\n";
        }
        else {
            std::cout << "未找到该姓名的学生！\n";
        }
    }
    else {
        std::cout << "无效选择！\n";
    }
}

void modifyStudent(std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "当前无学生信息！\n";
        return;
    }

    std::cout << "查找方式：1.按学号  2.按姓名\n";
    int choice = getValidInput<int>("请选择：");

    std::vector<Student>::iterator it; 

    if (choice == 1) {
        long long id = getValidInput<long long>("输入学号：");
        it = searchBy(students, id, &Student::getId);
    }
    else if (choice == 2) {
        std::string name = getLineInput("输入姓名：");
        it = searchBy(students, name, &Student::getName);
    }
    else {
        std::cout << "无效选择！\n";
        return;
    }

    if (it == students.end()) {
        std::cout << "未找到该学生！\n";
        return;
    }

    std::cout << "当前信息：\n";
    it->show();

    std::cout << "请输入新信息（直接回车表示不修改）：\n";

    std::cout << "新学号（回车跳过）：";
    std::string idStr;
    std::getline(std::cin, idStr);
    if (!idStr.empty()) {
        try {
            long long newId = std::stoll(idStr);
            it->setId(newId);
        }
        catch (...) {
            std::cout << "无效学号，保持原值。\n";
        }
    }

    std::cout << "新姓名（回车跳过）：";
    std::string newName;
    std::getline(std::cin, newName);
    if (!newName.empty()) {
        it->setName(newName);
    }

    std::cout << "新分数（回车跳过）：";
    std::string scoreStr;
    std::getline(std::cin, scoreStr);
    if (!scoreStr.empty()) {
        try {
            int newScore = std::stoi(scoreStr);
            it->setScore(newScore);
        }
        catch (...) {
            std::cout << "无效分数，保持原值。\n";
        }
    }

    std::cout << "修改成功！\n";
}

void displayStudents(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "当前无学生信息！\n";
        return;
    }

    std::cout << "学号\t姓名\t分数\n";
    for (const auto& stu : students) { 
        stu.show();
    }
}

void sortStudents(std::vector<Student>& students) {

    std::cout << "排序依据：1.学号  2.分数\n";
    int choice = getValidInput<int>("请选择：");

    if (choice == 1) {
        std::sort(students.begin(), students.end(),
            [](const Student& a, const Student& b) {
                return a.getId() < b.getId();
            });
        std::cout << "已按学号升序排序。\n";
    }
    else if (choice == 2) {
        std::sort(students.begin(), students.end(),
            [](const Student& a, const Student& b) {
                return a.getScore() > b.getScore(); 
            });
        std::cout << "已按分数降序排序。\n";
    }
    else {
        std::cout << "无效选择！\n";
    }
}

// ---------- 辅助函数 ----------

void clearInputBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// 处理错误
template<typename T>
T getValidInput(const std::string& prompt) {
    T value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInputBuffer();
            return value;
        }
        else {
            std::cin.clear();
            clearInputBuffer();
            std::cout << "输入无效，请重新输入。\n";
        }
    }
}

// ---------- 主函数 ----------
int main() {
    std::vector<Student> students;
    operate(students);
    return 0;
}