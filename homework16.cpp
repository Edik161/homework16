// homework16.cpp: определяет точку входа для приложения.
//

#include "homework16.h"

using namespace std;
Person::Person(std::string name, int age, std::string email)
    : name(name), age(age), email(email)
{
}

Person::Person(const Person& other)
    : name(other.name), age(other.age), email(other.email)
{
}

Person& Person::operator=(const Person& other)
{
    if (this != &other)
    {
        name = other.name;
        age = other.age;
        email = other.email;
    }
    return *this;
}

Person::~Person()
{
}

void Person::read()
{
    std::cout << "Enter name: ";
    std::cin >> name;
    std::cout << "Enter age: ";
    std::cin >> age;
    std::cout << "Enter email: ";
    std::cin >> email;
}

bool Person::validateEmail() const
{
    if (email.empty()) return false;
    
    // Простая проверка email
    bool hasAt = false;
    bool hasDot = false;
    
    for (char c : email) {
        if (c == '@') hasAt = true;
        if (c == '.') hasDot = true;
    }
    
    return hasAt && hasDot;
}

void Person::info() const
{
    std::cout << "Name: " << name
              << ", Age: " << age
              << ", Email: " << email
              << " (" << (validateEmail() ? "valid" : "invalid") << ")\n";
}

Student::Student(std::string name, int age, std::string email, 
                int studentNumber, double averageMark)
    : Person(name, age, email), studentNumber(studentNumber), averageMark(averageMark)
{
}

void Student::read()
{
    Person::read();
    std::cout << "Enter student number: ";
    std::cin >> studentNumber;
    std::cout << "Enter average mark: ";
    std::cin >> averageMark;
}

void Student::info() const
{
    Person::info();
    std::cout << "Student Number: " << studentNumber
              << ", Average Mark: " << averageMark << "\n";
}
Professor::Professor(std::string name, int age, std::string email, double salary)
    : Person(name, age, email), salary(salary)
{
}

void Professor::read()
{
    Person::read();
    std::cout << "Enter salary: ";
    std::cin >> salary;
}

void Professor::info() const
{
    Person::info();
    std::cout << "Salary: " << salary << "\n";
}
void count(const std::vector<Person*>& people)
{
    int students = 0;
    int professors = 0;
    
    for (const auto& person : people)
    {
        if (dynamic_cast<Student*>(person))
            students++;
        else if (dynamic_cast<Professor*>(person))
            professors++;
    }
    
    std::cout << "\n=== Statistics ===\n";
    std::cout << "Students: " << students << "\n";
    std::cout << "Professors: " << professors << "\n";
    std::cout << "Total: " << people.size() << "\n";
}

int main()
{
    std::vector<Person*> people;
    std::string command;
    
    std::cout << "Enter 'student', 'professor' or 'exit': ";
    while (std::cin >> command && command != "exit")
    {
        if (command == "student")
        {
            Student* student = new Student();
            student->read();
            people.push_back(student);
        }
        else if (command == "professor")
        {
            Professor* professor = new Professor();
            professor->read();
            people.push_back(professor);
        }
        
        std::cout << "Enter 'student', 'professor' or 'exit': ";
    }
    
    // Вывод информации о всех людях
    std::cout << "\n=== All People ===\n";
    for (const auto& person : people)
    {
        person->info();
        std::cout << "-----------------\n";
    }
    
    // Подсчет статистики
    count(people);
    
    // Очистка памяти
    for (auto person : people)
    {
        delete person;
    }
    
    return 0;
}