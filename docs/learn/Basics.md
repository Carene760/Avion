## Terminal stuff
printing stuff on terminal:
std::cout << "Hello"

adding end of line\going to line:
<< std::endl;

put inside a vairable from terminal:
std::cin >> x;


## Lists:
java: ArrayList<Integer> list = new ArrayList<>();
c++: 
#include <vector>
std::vector<Personne> list;
add:
list.push_back(x);
remove:
list.erase(index)
size: size()

## loop:
for (int x : v) {
    std::cout << x << std::endl;
}

## Arrays
int arr[] = {1, 2, 3};

## functions (like java):
**Functions must be declared before use (or use prototypes).**
int add(int a, int b) {
    return a + b;
}

## Classes:
```cpp
#include "Player.h"

// constructor
Player::Player(std::string name, int health) {
    this->name = name;
    this->health = health;
}

// getters
int Player::getHealth() const {
    return health;
}

std::string Player::getName() const {
    return name;
}

// setters
void Player::setHealth(int health) {
    this->health = health;
}

void Player::setName(std::string name) {
    this->name = name;
}

// method
void Player::takeDamage(int damage) {
    health -= damage;
}

```

Equivalent in .h

```cpp

#pragma once
#include <string>

class Player {
private:
    int health;
    std::string name;

public:
    // constructor
    Player(std::string name, int health);

    // getters
    int getHealth() const;
    std::string getName() const;

    // setters
    void setHealth(int health);
    void setName(std::string name);

    // methods
    void takeDamage(int damage);
};


```


we use it here:
```cpp

#include <iostream>
#include "Player.h"

int main() {
    Player p("Alex", 100);

    p.takeDamage(20);

    std::cout << p.getName()
              << " has "
              << p.getHealth()
              << " HP\n";
}

```

.h is like a blueprint and .cpp is the core code

<> are for system imports
"" are your own imports

```cpp


#pragma once
means include only once to the compiler
instead of doing: 
#ifndef PERSONNE_H
#define PERSONNE_H

// code

#endif

must be put inside the .h 


```


## String to numbers
```cpp


#include <string>

std::string numStr = "123";

// String to integer
int intValue = std::stoi(numStr);      // "123" → 123
long longValue = std::stol(numStr);     // to long
long long longLongValue = std::stoll(numStr); // to long long

// String to float/double
float floatValue = std::stof(numStr);   // "123" → 123.0f
double doubleValue = std::stod(numStr); // "123" → 123.0

// String to unsigned integer
unsigned int uintValue = std::stoul(numStr);  // unsigned long
unsigned long long ullValue = std::stoull(numStr);

```
## numbers to string

```cpp


#include <string>

int num = 123;

// Method 1: std::to_string() (easiest)
std::string str1 = std::to_string(num);        // "123"
std::string str2 = std::to_string(45.67f);     // "45.670000"

// Method 2: stringstream (more control over formatting)
#include <sstream>
std::stringstream ss;
ss << std::fixed << std::setprecision(2) << 45.67f;
std::string str3 = ss.str();  // "45.67"

// Method 3: sprintf (C-style, but works)
char buffer[50];
sprintf(buffer, "%.2f", 45.67f);
std::string str4 = buffer;  // "45.67"


```

Use ponter to avoid copying:
        Avion* avion;



casting:
```cpp
int i = std::stoi(str);
float f = std::stof(str);

std::string s1 = std::to_string(i);
std::string s2 = std::to_string(f);
```