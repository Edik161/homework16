// homework16.h : включаемый файл для стандартных системных включаемых файлов
// или включаемые файлы для конкретного проекта.

#pragma once
#include <iostream>
#include <string>
#include <regex>

class Person
{
public:
    Person(std::string name = "", int age = 0, std::string email = "");
    Person(const Person& other);
    Person& operator=(const Person& other);
    virtual ~Person();

    void read();
    bool validateEmail() const;
    virtual void info() const;

protected:
    std::string name;
    int age;
    std::string email;
};
class Student : public Person
{
public:
    Student(std::string name = "", int age = 0, std::string email = "", 
           int studentNumber = 0, double averageMark = 0.0);
    void read();
    void info() const override;

private:
    int studentNumber;
    double averageMark;
};
class Professor : public Person
{
public:
    Professor(std::string name = "", int age = 0, std::string email = "", 
             double salary = 0.0);
    void read();
    void info() const override;

private:
    double salary;
};