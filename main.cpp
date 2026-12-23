#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <memory>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <numeric>
#include <limits>
#include <stdexcept>
using namespace std;
int readInt(const string& promt, int minV, int maxV) {
    cout << promt;
    int v;
    if (!(cin >> v)) { // Проверяем, удалось ли считать целое число
        cin.clear(); cin.ignore(10000, '\n'); // Сбрасываем флаг ошибки потока и очищаем буфер
        throw invalid_argument("Ожидалось целое число"); // Бросаем исключение
    }
    cin.ignore(10000, '\n');
    if (v < minV || v > maxV) // Проверяем, попадает ли число в допустимый диапазон
        throw out_of_range("Значение должно быть в диапазоне");
    return v;
}

double readDouble(const string& promt, double minV, double maxV) {
    cout << promt;
    double v; 
    if (!(cin >> v)) {
        cin.clear(); cin.ignore(10000, '\n');
        throw invalid_argument("Ожидалось число");
    }
    cin.ignore(10000, '\n');
    if (v < minV || v > maxV)
        throw out_of_range("Значение должно быть в диапазоне");
    return v;
}
// Безопасное чтение непустой строки
string readNonEmpty(const string& promt) {
    cout << promt;
    string s;
    getline(cin, s); // Читаем всю строку целиком
    if (s.empty()) // Если пользователь ничего не ввёл - ошибка
        throw invalid_argument("Строка не может быть пустой");
    return s;
}

class Course {
protected:
    string id, title, teacher, day, time, room;
public:
    Course(string id, string title, string teacher,
        string day, string time, string room)
        : id(move(id)), title(move(title)), teacher(move(teacher)),
        day(move(day)), time(move(time)), room(move(room)) {
    }
    virtual ~Course() = default;
    const string& getId() const { return id; }
    const string& getTitle() const { return title; }
    const string& getTeacher() const { return teacher; }
    const string& getDay() const { return day; }
    const string& getTime() const { return time; }
    const string& getRoom() const { return room; }
    virtual string getType() const = 0;
    virtual void conduct() const = 0;
    virtual void print() const = 0;
};

class LectureCourse : public Course {
    int hours; bool slides;
public:
    LectureCourse(string id, string t, string teach, string d, string tm, string r, int h, bool s)
        : Course(move(id), move(t), move(teach), move(d), move(tm), move(r)),
        hours(h), slides(s) {
    }
    string getType() const override { return "Лекция"; }
    void conduct() const override {
        cout << "  Лекция (" << hours << " ч., слайды: " << (slides ? "да" : "нет") << ")\n";
    }
    void print() const override {
        cout << "[" << id << "] " << getType() << ": " << title
            << " | " << teacher << " | " << day << " " << time
            << " | ауд. " << room << "\n";
        conduct();
    }
    int getHours() const { return hours; }
    bool getSlides() const { return slides; }
};

class LabCourse : public Course {
    int labs; string software;
public:
    LabCourse(string id, string t, string teach, string d, string tm, string r,
        int l, string sw)
        : Course(move(id), move(t), move(teach), move(d), move(tm), move(r)),
        labs(l), software(move(sw)) {
    }
    string getType() const override { return "Лабораторная"; }
    void conduct() const override {
        cout << "  Лабораторная (" << labs << " работ, ПО: " << software << ")\n";
    }
    void print() const override {
        cout << "[" << id << "] " << getType() << ": " << title
            << " | " << teacher << " | " << day << " " << time
            << " | ауд. " << room << "\n";
        conduct();
    }
    int getLabs() const { return labs; }
    const string& getSoftware() const { return software; }
};

class ExamCourse : public Course {
    int maxPoints; bool oral;
public:
    ExamCourse(string id, string t, string teach, string d, string tm, string r,
        int mp, bool o)
        : Course(move(id), move(t), move(teach), move(d), move(tm), move(r)),
        maxPoints(mp), oral(o) {
    }
    string getType() const override { return "Экзамен"; }
    void conduct() const override {
        cout << "  Экзамен (" << (oral ? "устный" : "письменный")
            << ", макс. " << maxPoints << ")\n";
    }
    void print() const override {
        cout << "[" << id << "] " << getType() << ": " << title
            << " | " << teacher << " | " << day << " " << time
            << " | ауд. " << room << "\n";
        conduct();
    }
    int getMaxPoints() const { return maxPoints; }
    bool isOral() const { return oral; }
};

class GradingStrategy {
public:
    virtual string evaluate(const vector<double>& marks) const = 0;
    virtual string getName() const = 0;
    virtual ~GradingStrategy() = default;
};

class ECTSStrategy : public GradingStrategy {
public:
    string getName() const override { return "ECTS (A-F)"; }
    string evaluate(const vector<double>& marks) const override {
        if (marks.empty()) return "Нет оценок";
        double avg = accumulate(marks.begin(), marks.end(), 0.0) / marks.size();
        ostringstream oss;
        oss << fixed << setprecision(1) << "Средний " << avg << " -> ";
        if (avg >= 90) oss << "A";
        else if (avg >= 80) oss << "B";
        else if (avg >= 70) oss << "C";
        else if (avg >= 60) oss << "D";
        else oss << "F";
        return oss.str();
    }
};

// Студенты
class Student {
protected:
    string id, name, faculty;
    int course;
public:
    map<string, vector<double>> grades;
    // Конструктор базового класса
    Student(string id, string name, int course, string faculty)
        : id(move(id)), name(move(name)), faculty(move(faculty)), course(course) {
    } // Виртуальный деструктор
    virtual ~Student() = default;
    // Геттеры
    const string& getId() const { return id; }
    const string& getName() const { return name; }
    int getCourse() const { return course; }
    const string& getFaculty() const { return faculty; }
    // Добавить оценку по курсу
    void addGrade(const string& cid, double mark) { grades[cid].push_back(mark); }
    // Подсчёт среднего балла по всем оценкам
    double average() const {
        double sum = 0; int cnt = 0;
        for (const auto& [cid, marks] : grades) {
            sum += accumulate(marks.begin(), marks.end(), 0.0);
            cnt += (int)marks.size();
        }
        return cnt ? sum / cnt : 0.0;
    }
    // виртуальные методы
    virtual string getDegree() const = 0;
    virtual string getExtraInfo() const = 0;
    // Виртуальный вывод информации
    virtual void print() const {
        cout << "[" << id << "] " << name << " (" << getDegree()
            << ", " << course << " курс, фак-т: " << faculty
            << ", ср. балл: " << fixed << setprecision(1) << average()
            << ", " << getExtraInfo() << ")\n";
        for (auto& [cid, marks] : grades) {
            cout << "   " << cid << ":";
            for (double m : marks) cout << " " << m;
            cout << "\n";
        }
    }
};

class BachelorStudent : public Student {
    string group;
public: // Конструктор по умолчанию
    BachelorStudent(string id, string name, int course, string faculty, string group)
        : Student(move(id), move(name), course, move(faculty)), group(move(group)) {
    } // Геттеры
    string getDegree() const override { return "Бакалавр"; }
    string getExtraInfo() const override { return "группа: " + group; }
    const string& getGroup() const { return group; }
};

class MasterStudent : public Student {
    string specialization;
public: // Конструктор по умолчанию
    MasterStudent(string id, string name, int course, string faculty, string spec)
        : Student(move(id), move(name), course, move(faculty)), specialization(move(spec)) {
    } // Геттеры
    string getDegree() const override { return "Магистр"; }
    string getExtraInfo() const override { return "специализация: " + specialization; }
    const string& getSpecialization() const { return specialization; }
};

class PhDStudent : public Student {
    string topic;
public: // Конструктор по умолчанию
    PhDStudent(string id, string name, int course, string faculty, string topic)
        : Student(move(id), move(name), course, move(faculty)), topic(move(topic)) {
    } // Геттеры
    string getDegree() const override { return "Аспирант"; }
    string getExtraInfo() const override { return "тема: " + topic; }
    const string& getTopic() const { return topic; }
};

// СИСТЕМА
class CourseSystem {
    vector<unique_ptr<Course>> courses; // Контейнеры
    vector<unique_ptr<Student>> students;
    // Поиск курса по ID
    Course* findCourse(const string& id) const {
        for (const auto& c : courses) if (c->getId() == id) return c.get();
        return nullptr;
    } // Поиск студента по ID
    Student* findStudent(const string& id) const {
        for (const auto& s : students) if (s->getId() == id) return s.get();
        return nullptr;
    }
public:
    void addCourse(unique_ptr<Course> c) { 
        if (findCourse(c->getId())) { cout << "Курс уже есть!\n"; return; }
        courses.push_back(move(c));
    }
    void addStudent(unique_ptr<Student> s) { // Принимаем unique_ptr, чтобы владение объектом перешло системе
        if (findStudent(s->getId())) { cout << "Студент уже есть!\n"; return; }
        students.push_back(move(s)); // Перемещаем владение в вектор
    } // Выставление оценки
    void addGrade(const string& sid, const string& cid, double mark) {
        if (!findCourse(cid)) { cout << "Курс не найден!\n"; return; }
        auto* st = findStudent(sid);
        if (!st) { cout << "Студент не найден!\n"; return; }
        st->addGrade(cid, mark);
        cout << "Оценка " << mark << " выставлена.\n";
    }
    void removeCourse(const string& id) {
        auto it = find_if(courses.begin(), courses.end(),
            [&](const unique_ptr<Course>& c) { return c->getId() == id; });
        if (it == courses.end()) throw out_of_range("Курс не найден");
        courses.erase(it);
    } // Удаление студента по ID
    void removeStudent(const string& id) {
        auto it = find_if(students.begin(), students.end(),
            [&](const unique_ptr<Student>& s) { return s->getId() == id; });
        if (it == students.end()) throw out_of_range("Студент не найден");
        students.erase(it);
    }
    void showCourses() const {
        cout << "\nКУРСЫ\n";
        for (auto& c : courses) { c->print(); cout << "---\n"; }
    }
    void showSchedule() const {
        if (courses.empty()) throw logic_error("Расписание пусто");
        vector<const Course*> v;
        for (const auto& c : courses) v.push_back(c.get());
        sort(v.begin(), v.end(), [](const Course* a, const Course* b) {
            return tie(a->getDay(), a->getTime()) < tie(b->getDay(), b->getTime());
            });
        cout << "\nРАСПИСАНИЕ\n";
        for (const auto* c : v)
            cout << c->getDay() << " " << c->getTime()
            << " | " << c->getType() << " " << c->getId()
            << " | " << c->getRoom() << "\n";
    } // вывод студентов
    void showStudents() const {
        cout << "\nСТУДЕНТЫ\n";
        for (auto& s : students) { s->print(); cout << "---\n"; }
    }
    void sortCourses(int mode) {
        if (courses.empty()) throw logic_error("Нечего сортировать: список курсов пуст");
        if (mode == 1) {
            sort(courses.begin(), courses.end(),
                [](const unique_ptr<Course>& a, const unique_ptr<Course>& b) {
                    return a->getId() < b->getId();
                });
            cout << "Курсы отсортированы по ID.\n";
        }
        else {
            sort(courses.begin(), courses.end(),
                [](const unique_ptr<Course>& a, const unique_ptr<Course>& b) {
                    return tie(a->getDay(), a->getTime()) < tie(b->getDay(), b->getTime());
                });
            cout << "Курсы отсортированы по дню и времени.\n";
        }
    }
    // Сортировка студентов: 1 - средний балл, 2 - курс, 3 - имя
    void sortStudents(int mode) {
        if (students.empty()) throw logic_error("Нечего сортировать: список студентов пуст");
        if (mode == 1) {
            sort(students.begin(), students.end(),
                [](const unique_ptr<Student>& a, const unique_ptr<Student>& b) {
                    return a->average() > b->average();
                });
            cout << "Студенты отсортированы по среднему баллу (убыв.).\n";
        }
        else if (mode == 2) {
            sort(students.begin(), students.end(),
                [](const unique_ptr<Student>& a, const unique_ptr<Student>& b) {
                    return a->getCourse() < b->getCourse();
                });
            cout << "Студенты отсортированы по курсу.\n";
        }
        else {
            sort(students.begin(), students.end(),
                [](const unique_ptr<Student>& a, const unique_ptr<Student>& b) {
                    return a->getName() < b->getName();
                });
            cout << "Студенты отсортированы по имени.\n";
        }
    }
    void searchCourse(const string& id) const {
        const Course* c = findCourse(id);
        if (!c) throw out_of_range("Курс с ID " + id + " не найден");
        c->print();
    }
    void searchCoursesByType(const string& type) const {
        if (courses.empty()) throw logic_error("Список курсов пуст");
        bool found = false;
        for (const auto& c : courses) {
            if (c->getType() == type) {
                c->print(); cout << "---\n"; found = true;
            }
        }
        if (!found) throw out_of_range("Курсы типа \"" + type + "\" не найдены");
    }  
    void searchStudent(const string& id) const {
        for (const auto& s : students) {
            if (s->getId() == id) { s->print(); return; }
        }
        throw out_of_range("Студент с ID " + id + " не найден");
    }
    // Поиск студентов: 1 - имя, 2 - курс, 3 - факультет
    void searchStudentsByCriterion(int crit, const string& value) const {
        if (students.empty()) throw logic_error("Список студентов пуст");
        bool found = false;
        for (const auto& s : students) {
            bool match = false;
            if (crit == 1) match = s->getName().find(value) != string::npos;
            else if (crit == 2) match = to_string(s->getCourse()) == value;
            else if (crit == 3) match = s->getFaculty().find(value) != string::npos;

            if (match) { s->print(); cout << "---\n"; found = true; }
        }
        if (!found) throw out_of_range("Студенты по критерию \"" + value + "\" не найдены");
    } // Применение стратегии оценивания
    void evaluate(const string& sid, const string& cid, const GradingStrategy& strat) const {
        for (const auto& s : students) {
            if (s->getId() == sid) {
                auto it = s->grades.find(cid);
                if (it == s->grades.end()) { cout << "Нет оценок.\n"; return; }
                cout << s->getName() << " / " << cid << " [" << strat.getName() << "]: "
                    << strat.evaluate(it->second) << "\n";
                return;
            }
        }
        cout << "Студент не найден.\n";
    } // Сохранение в файл
    bool saveToFile(const string& fname) const {
        ofstream f(fname);
        if (!f) return false;

        // Курсы: id|title|teacher|day|time|room|kind|p1|p2
        f << courses.size() << "\n";
        for (auto& c : courses) {
            f << c->getId() << "|" << c->getTitle() << "|" << c->getTeacher() << "|"
                << c->getDay() << "|" << c->getTime() << "|" << c->getRoom() << "|";
            if (auto* l = dynamic_cast<const LectureCourse*>(c.get()))
                f << "L|" << l->getHours() << "|" << l->getSlides() << "\n";
            else if (auto* lab = dynamic_cast<const LabCourse*>(c.get()))
                f << "LAB|" << lab->getLabs() << "|" << lab->getSoftware() << "\n";
            else if (auto* e = dynamic_cast<const ExamCourse*>(c.get()))
                f << "E|" << e->getMaxPoints() << "|" << e->isOral() << "\n";
        }

        // Студенты: kind|id|name|course|faculty|extra
        f << students.size() << "\n";
        for (auto& s : students) {
            if (auto* b = dynamic_cast<const BachelorStudent*>(s.get()))
                f << "B|" << b->getId() << "|" << b->getName() << "|"
                << b->getCourse() << "|" << b->getFaculty() << "|" << b->getGroup() << "\n";
            else if (auto* m = dynamic_cast<const MasterStudent*>(s.get()))
                f << "M|" << m->getId() << "|" << m->getName() << "|"
                << m->getCourse() << "|" << m->getFaculty() << "|" << m->getSpecialization() << "\n";
            else if (auto* p = dynamic_cast<const PhDStudent*>(s.get()))
                f << "P|" << p->getId() << "|" << p->getName() << "|"
                << p->getCourse() << "|" << p->getFaculty() << "|" << p->getTopic() << "\n";
        }

        // Оценки
        for (auto& s : students) {
            for (auto& [cid, marks] : s->grades) {
                f << "G|" << s->getId() << "|" << cid;
                for (double m : marks) f << "|" << m;
                f << "\n";
            }
        }
        return true;
    } // Загрузка из файла
    void loadFromFile(const string& fname) {
        ifstream f(fname);
        if (!f.is_open())
            throw runtime_error("Не удалось открыть файл для чтения: " + fname);
        // Временные контейнеры
        vector<unique_ptr<Course>> newCourses;
        vector<unique_ptr<Student>> newStudents;
        // Чтение курсов
        size_t cCount = 0;
        if (!(f >> cCount))
            throw runtime_error("Некорректный формат файла (нет числа курсов)");
        f.ignore(numeric_limits<streamsize>::max(), '\n');
        
        for (size_t i = 0; i < cCount; ++i) {
            string line;
            if (!getline(f, line))
                throw runtime_error("Неожиданный конец файла при чтении курсов");
            istringstream ss(line);
            string id, title, teacher, day, time, room, kind, p1, p2;
            getline(ss, id, '|');
            getline(ss, title, '|');
            getline(ss, teacher, '|');
            getline(ss, day, '|');
            getline(ss, time, '|');
            getline(ss, room, '|');
            getline(ss, kind, '|');
            getline(ss, p1, '|');
            getline(ss, p2, '|');
            if (kind == "L")
                newCourses.push_back(make_unique<LectureCourse>(
                    id, title, teacher, day, time, room, stoi(p1), p2 == "1"));
            else if (kind == "LAB")
                newCourses.push_back(make_unique<LabCourse>(
                    id, title, teacher, day, time, room, stoi(p1), p2));
            else if (kind == "E")
                newCourses.push_back(make_unique<ExamCourse>(
                    id, title, teacher, day, time, room, stoi(p1), p2 == "1"));
            else
                throw runtime_error("Неизвестный тип курса в файле: " + kind);
        }
        // Чтение студентов
        size_t sCount = 0;
        if (!(f >> sCount))
            throw runtime_error("Некорректный формат файла (нет числа студентов)");
        f.ignore(numeric_limits<streamsize>::max(), '\n');

        for (size_t i = 0; i < sCount; ++i) {
            string line;
            if (!getline(f, line))
                throw runtime_error("Неожиданный конец файла при чтении студентов");
            istringstream ss(line);
            string kind, id, name, courseStr, faculty, extra;
            getline(ss, kind, '|');
            getline(ss, id, '|');
            getline(ss, name, '|');
            getline(ss, courseStr, '|');
            getline(ss, faculty, '|');
            getline(ss, extra);
            int course = stoi(courseStr);

            if (kind == "B")
                newStudents.push_back(make_unique<BachelorStudent>(id, name, course, faculty, extra));
            else if (kind == "M")
                newStudents.push_back(make_unique<MasterStudent>(id, name, course, faculty, extra));
            else if (kind == "P")
                newStudents.push_back(make_unique<PhDStudent>(id, name, course, faculty, extra));
            else
                throw runtime_error("Неизвестный тип студента в файле: " + kind);
        }
        // Чтение оценок
        string line;
        while (getline(f, line)) {
            if (line.rfind("G|", 0) == 0) {
                istringstream ss(line);
                string tag, sid, cid, val;
                getline(ss, tag, '|');
                getline(ss, sid, '|');
                getline(ss, cid, '|');
                for (auto& st : newStudents) {
                    if (st->getId() == sid) {
                        while (getline(ss, val, '|'))
                            if (!val.empty()) st->addGrade(cid, stod(val));
                        break;
                    }
                }
            }
        }
        // Заменяем старые данные новыми
        courses = move(newCourses);
        students = move(newStudents);
        cout << "Данные загружены из " << fname << "\n";
    }
    // Демо-данные
    void loadDemo() {
        courses.clear(); students.clear();
        addCourse(make_unique<LectureCourse>("101", "Алгоритмы", "Иванов",
            "Пн", "09:00", "А-101", 36, true));
        addCourse(make_unique<LabCourse>("102", "C++", "Петрова",
            "Вт", "11:30", "К-3", 8, "CLion"));
        addCourse(make_unique<ExamCourse>("201", "БД", "Сидоров",
            "Чт", "14:00", "Б-205", 100, true));

        addStudent(make_unique<BachelorStudent>("1", "Алексей", 2, "ИТ", "ИТ-21"));
        addStudent(make_unique<MasterStudent>("2", "Мария", 1, "ИТ", "Анализ данных"));
        addStudent(make_unique<PhDStudent>("3", "Дмитрий", 1, "ИТ", "Машинное обучение"));

        addGrade("1", "101", 85);
        addGrade("1", "101", 92);
        addGrade("2", "101", 78);
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    CourseSystem sys;
    const string file = "courses.txt";

    while (true) {
        cout << "\nСИСТЕМА УПРАВЛЕНИЯ КУРСАМИ\n"
            << "1. Демо-данные\n"
            << "2. Добавить лекцию\n"
            << "3. Добавить лабораторную\n"
            << "4. Добавить экзамен\n"
            << "5. Добавить студента\n"
            << "6. Выставить оценку\n"
            << "7. Удалить курс по ID\n"
            << "8. Удалить студента по ID\n"
            << "9. Показать курсы\n"
            << "10. Показать студентов\n"
            << "11. Показать расписание\n"
            << "12. Сортировка курсов (1-ID, 2-день/время)\n"
            << "13. Сортировка студентов (1-ср.балл, 2-курс, 3-имя)\n"
            << "14. Поиск курса по ID\n"
            << "15. Поиск курсов по типу\n"
            << "16. Поиск студента по ID\n"
            << "17. Поиск студентов (1-имя, 2-курс, 3-факультет)\n"
            << "18. Оценить по ECTS\n"
            << "19. Сохранить в файл\n"
            << "20. Загрузить из файла\n"
            << "0. Выход\n> ";

        int cmd;
        if (!(cin >> cmd)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка: введите число.\n";
            continue;
        }
        cin.ignore(10000, '\n');

        try {
            switch (cmd) {
            case 0: return 0;
            case 1: sys.loadDemo(); break;
            case 2: {
                string id = readNonEmpty("ID курса: ");
                string title = readNonEmpty("Название: ");
                string teacher = readNonEmpty("Преподаватель: ");
                string day = readNonEmpty("День: ");
                string time = readNonEmpty("Время: ");
                string room = readNonEmpty("Аудитория: ");
                int hours = readInt("Часов: ", 1, 300);
                int sl = readInt("Слайды (1-да, 0-нет): ", 0, 1);
                sys.addCourse(make_unique<LectureCourse>(
                    id, title, teacher, day, time, room, hours, sl == 1));
                cout << "Лекция добавлена.\n";
                break;
            }
            case 3: {
                string id = readNonEmpty("ID курса: ");
                string title = readNonEmpty("Название: ");
                string teacher = readNonEmpty("Преподаватель: ");
                string day = readNonEmpty("День: ");
                string time = readNonEmpty("Время: ");
                string room = readNonEmpty("Аудитория: ");
                int labs = readInt("Кол-во лаб.: ", 1, 100);
                string sw = readNonEmpty("ПО: ");
                sys.addCourse(make_unique<LabCourse>(
                    id, title, teacher, day, time, room, labs, sw));
                cout << "Лабораторная добавлена.\n";
                break;
            }
            case 4: {
                string id = readNonEmpty("ID курса: ");
                string title = readNonEmpty("Название: ");
                string teacher = readNonEmpty("Преподаватель: ");
                string day = readNonEmpty("День: ");
                string time = readNonEmpty("Время: ");
                string room = readNonEmpty("Аудитория: ");
                int mp = readInt("Макс. балл: ", 1, 1000);
                int orl = readInt("Устный (1-да, 0-нет): ", 0, 1);
                sys.addCourse(make_unique<ExamCourse>(
                    id, title, teacher, day, time, room, mp, orl == 1));
                cout << "Экзамен добавлен.\n";
                break;
            }
            case 5: {
                int type = readInt("Тип (1-Бакалавр, 2-Магистр, 3-Аспирант): ", 1, 3);
                string id = readNonEmpty("ID студента: ");
                string name = readNonEmpty("ФИО: ");
                int course = readInt("Курс обучения: ", 1, 6);
                string faculty = readNonEmpty("Факультет: ");
                if (type == 1) {
                    string grp = readNonEmpty("Группа: ");
                    sys.addStudent(make_unique<BachelorStudent>(id, name, course, faculty, grp));
                }
                else if (type == 2) {
                    string spec = readNonEmpty("Специализация: ");
                    sys.addStudent(make_unique<MasterStudent>(id, name, course, faculty, spec));
                }
                else {
                    string topic = readNonEmpty("Тема исследования: ");
                    sys.addStudent(make_unique<PhDStudent>(id, name, course, faculty, topic));
                }
                cout << "Студент добавлен.\n";
                break;
            }
            case 6: {
                string sid = readNonEmpty("ID студента: ");
                string cid = readNonEmpty("ID курса: ");
                double mark = readDouble("Оценка (0-100): ", 0, 100);
                sys.addGrade(sid, cid, mark);
                break;
            }
            case 7: sys.removeCourse(readNonEmpty("ID курса для удаления: ")); break;
            case 8: sys.removeStudent(readNonEmpty("ID студента для удаления: ")); break;
            case 9: sys.showCourses(); break;
            case 10: sys.showStudents(); break;
            case 11: sys.showSchedule(); break;
            case 12: {
                int m = readInt("Режим (1-ID, 2-день/время): ", 1, 2);
                sys.sortCourses(m);
                break;
            }
            case 13: {
                int m = readInt("Режим (1-ср.балл, 2-курс, 3-имя): ", 1, 3);
                sys.sortStudents(m);
                break;
            }
            case 14: sys.searchCourse(readNonEmpty("ID курса: ")); break;
            case 15: sys.searchCoursesByType(readNonEmpty("Тип (Лекция/Лабораторная/Экзамен): ")); break;
            case 16: sys.searchStudent(readNonEmpty("ID студента: ")); break;
            case 17: {
                int crit = readInt("Критерий (1-имя, 2-курс, 3-факультет): ", 1, 3);
                string val = readNonEmpty("Значение: ");
                sys.searchStudentsByCriterion(crit, val);
                break;
            }
            case 18: {
                string sid = readNonEmpty("ID студента: ");
                string cid = readNonEmpty("ID курса: ");
                ECTSStrategy strat;
                sys.evaluate(sid, cid, strat);
                break;
            }
            case 19: sys.saveToFile(file); break;
            case 20: sys.loadFromFile(file); break;
            default: cout << "Неизвестная команда.\n";
            }
        }
        catch (const invalid_argument& e) {
            cerr << "Ошибка ввода: " << e.what() << "\n";
        }
        catch (const out_of_range& e) {
            cerr << "Ошибка диапазона/поиска: " << e.what() << "\n";
        }
        catch (const logic_error& e) {
            cerr << "Логическая ошибка: " << e.what() << "\n";
        }
        catch (const runtime_error& e) {
            cerr << "Ошибка выполнения/файла: " << e.what() << "\n";
        }
        catch (const exception& e) {
            cerr << "Общая ошибка: " << e.what() << "\n";
        }
    }
    return 0;
}