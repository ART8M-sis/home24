// home24.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <string>
#include <Windows.h>

using namespace std;

class Student {
private:
    string name;
    int age;
public:
    Student(string n = "", int a = 0) : name(n), age(a) {}

    string getName() const { return name; }
    void display() const {
        cout << name << " (" << age << " років)" << endl;
    }
};

class Group {
private:
    string groupName;
    Student* students;
    int size;
    int capacity;

    void resize() {
        capacity = capacity == 0 ? 2 : capacity * 2;
        Student* newStudents = new Student[capacity];
        for (int i = 0; i < size; i++) {
            newStudents[i] = students[i];
        }
        delete[] students;
        students = newStudents;
    }

public:
    Group(string name = "") : groupName(name), students(nullptr), size(0), capacity(0) {}

    ~Group() {
        delete[] students;
    }

    void addStudent(string name, int age) {
        if (size >= capacity) resize();
        students[size++] = Student(name, age);
    }

    void removeStudent(string name) {
        for (int i = 0; i < size; i++) {
            if (students[i].getName() == name) {
                for (int j = i; j < size - 1; j++) {
                    students[j] = students[j + 1];
                }
                size--;
                break;
            }
        }
    }

    void show() {
        cout << "\nГрупа: " << groupName << endl;
        for (int i = 0; i < size; i++) {
            cout << i + 1 << ". ";
            students[i].display();
        }
        if (size == 0) cout << "Немає студентів\n";
    }
};

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    Group* group = nullptr;
    int choice;

    while (true) {
        cout << "\n1. Створити групу\n2. Додати студента\n3. Видалити студента\n4. Показати групу\n5. Вийти\n> ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            if (group) delete group;
            string name;
            cout << "Назва групи: ";
            getline(cin, name);
            group = new Group(name);
        }
        else if (choice == 2 && group) {
            string name;
            int age;
            cout << "Ім'я: ";
            getline(cin, name);
            cout << "Вік: ";
            cin >> age;
            cin.ignore();
            group->addStudent(name, age);
        }
        else if (choice == 3 && group) {
            string name;
            cout << "Ім'я для видалення: ";
            getline(cin, name);
            group->removeStudent(name);
        }
        else if (choice == 4 && group) {
            group->show();
        }
        else if (choice == 5) {
            if (group) delete group;
            break;
        }
        else {
            cout << "Помилка!\n";
        }
    }
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
