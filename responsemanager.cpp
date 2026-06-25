#include "responsemanager.h"

ResponseManager::ResponseManager() {
    loadDefaults();
}

void ResponseManager::addResponse(const QString& keyword, const QString& response) {
    m_responses[keyword] = response;
    if (!m_keywordOrder.contains(keyword))
        m_keywordOrder.append(keyword);
}

QString ResponseManager::findResponse(const QString& input) const {
    QString lower = input.toLower();
    for (const QString& keyword : m_keywordOrder) {
        if (lower.contains(keyword))
            return m_responses[keyword];
    }
    return "";
}

bool ResponseManager::hasKeyword(const QString& keyword) const {
    return m_responses.contains(keyword);
}

void ResponseManager::loadDefaults() {
    // OOP / Programming FAQs
    addResponse("what is oop",
                "OOP stands for Object-Oriented Programming. It's a programming paradigm "
                "based on the concept of objects, which bundle data and behaviour together. "
                "The four pillars are Encapsulation, Abstraction, Inheritance, and Polymorphism.");

    addResponse("encapsulation",
                "Encapsulation means hiding internal details of a class and exposing only "
                "what is necessary. In C++, private members combined with public getters/setters "
                "achieve encapsulation.");

    addResponse("inheritance",
                "Inheritance allows a class to derive properties and behaviour from another class. "
                "In C++, use the colon syntax: class Derived : public Base {}.");

    addResponse("polymorphism",
                "Polymorphism lets you call the same function on different object types and get "
                "different behaviour. In C++, virtual functions and pointers to base classes "
                "enable runtime polymorphism.");

    addResponse("abstraction",
                "Abstraction hides complex implementation details behind a simple interface. "
                "In C++, pure virtual functions (= 0) create abstract classes that cannot be "
                "instantiated directly.");

    addResponse("virtual",
                "A virtual function in C++ allows derived classes to override it. Declaring "
                "a function as 'virtual' in the base class enables runtime polymorphism.");

    addResponse("constructor",
                "A constructor is a special member function called when an object is created. "
                "It has the same name as the class and no return type.");

    addResponse("destructor",
                "A destructor is called when an object is destroyed. It has the same name as "
                "the class preceded by a tilde (~). Always declare it virtual in base classes.");

    addResponse("pointer",
                "A pointer stores the memory address of another variable. In C++, use * to "
                "declare and dereference a pointer, and & to get an address.");

    addResponse("qt",
                "Qt is a cross-platform C++ framework for building desktop and mobile applications. "
                "It provides widgets for GUI, signals/slots for event handling, and modules for "
                "networking, databases, and more.");

    addResponse("sql",
                "SQL (Structured Query Language) is used to manage relational databases. Common "
                "commands: SELECT (read), INSERT (create), UPDATE (modify), DELETE (remove).");

    addResponse("sqlite",
                "SQLite is a lightweight, file-based relational database. Qt provides the "
                "QSqlDatabase and QSqlQuery classes to work with SQLite easily.");

    addResponse("class",
                "A class is a blueprint for creating objects. It bundles data (attributes) "
                "and functions (methods) together. In C++: class MyClass { public: int x; };");

    addResponse("object",
                "An object is an instance of a class. When you write MyClass obj; you create "
                "an object named obj from the MyClass blueprint.");

    addResponse("template",
                "Templates in C++ allow writing generic code that works with any data type. "
                "Example: template<typename T> T add(T a, T b) { return a + b; }");

    addResponse("stl",
                "The Standard Template Library (STL) provides ready-made containers (vector, "
                "map, list), algorithms (sort, find), and iterators. It is part of the C++ standard library.");

    addResponse("vector",
                "std::vector is a dynamic array from the C++ STL. It can grow and shrink "
                "automatically. Use push_back() to add elements and size() to get the count.");

    addResponse("map",
                "std::map stores key-value pairs in sorted order. Insert with m[key] = value; "
                "and look up with m.find(key) or m[key].");

    addResponse("exception",
                "Exceptions in C++ handle runtime errors. Use try { } catch(exception& e) { } "
                "to catch errors, and throw to raise them.");

    addResponse("smart pointer",
                "Smart pointers automatically manage memory. std::unique_ptr owns an object "
                "exclusively; std::shared_ptr allows shared ownership. Prefer them over raw pointers.");

    addResponse("signal",
                "Qt signals and slots provide a type-safe event system. A signal is emitted "
                "when something happens; connected slots respond automatically.");

    // General knowledge FAQs
    addResponse("time",
                "I don't have a real-time clock, but your system time is shown in the title bar. "
                "You can also type 'what time is it' to your OS assistant!");

    addResponse("weather",
                "I'm a programming assistant without internet access. For weather, please check "
                "a weather website or app on your device.");

    addResponse("joke",
                "Why do programmers prefer dark mode? Because light attracts bugs! 🐛");

    addResponse("help",
                "I can answer questions about OOP, C++, Qt, SQL, and general programming concepts. "
                "Try asking about: encapsulation, inheritance, polymorphism, Qt signals, SQLite, "
                "or any C++ topic!");

    addResponse("who are you",
                "I'm a rule-based AI Chatbot Simulator built with C++ and Qt. I know about OOP, "
                "C++, Qt, and SQL. Ask me anything about programming!");

    addResponse("thank",
                "You're welcome! Happy to help with any programming questions.");

    addResponse("project",
                "This project is an AI Chatbot Simulator built for the OOP Lab. It uses C++ with "
                "Qt GUI and SQLite database. The architecture demonstrates Encapsulation, Abstraction, "
                "Inheritance, and Polymorphism.");
}