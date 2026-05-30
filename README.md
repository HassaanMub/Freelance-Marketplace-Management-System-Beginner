# Freelance Marketplace Management System

A console-based C++ application that simulates a simple freelance marketplace. The system allows management of **Clients**, **Freelancers**, and **Projects**, while supporting file-based data persistence.

## Features

### Client Management

* Add new clients
* Edit client details
* Delete clients
* Display all client profiles
* Assign projects to clients

### Freelancer Management

* Add new freelancers
* Edit freelancer details
* Delete freelancers
* Display all freelancer profiles
* Assign projects to freelancers

### Project Management

* Add projects
* Edit project information
* Delete projects
* Display all projects
* Link projects to clients

### Data Persistence

* Save all data to text files
* Load data automatically when the program starts
* Separate storage for:

  * Clients
  * Freelancers
  * Projects

## Object-Oriented Programming Concepts Used

This project demonstrates several OOP concepts:

### Classes and Objects

* `User`
* `Client`
* `Freelancer`
* `Project`
* `Marketplace`

### Inheritance

* `Client` inherits from `User`
* `Freelancer` inherits from `User`

### Polymorphism

* Pure virtual functions in the `User` base class
* Runtime binding through overridden methods

### Encapsulation

* Private data members
* Public getter and setter functions

### Abstraction

* Abstract base class (`User`) defining common behavior

## File Structure

```text
clients.txt       -> Stores client information
freelancers.txt   -> Stores freelancer information
projects.txt      -> Stores project information
FMS.cpp          -> Source code
```

## How to Compile

Using g++:

```bash
g++ FMS.cpp -o marketplace
```

Run the program:

```bash
./marketplace
```

On Windows:

```bash
marketplace.exe
```

## Main Menu

```text
1. Manage Freelancers
2. Manage Clients
3. Manage Projects
4. Display All Freelancers
5. Display All Clients
6. Display All Projects
7. Save & Exit
```

## Learning Outcomes

Through this project, the following concepts were practiced:

* Object-Oriented Programming in C++
* File Handling
* Dynamic Memory Allocation
* Vectors and STL
* Inheritance and Polymorphism
* Data Persistence
* Menu-Driven Program Design

## Future Improvements

* Search functionality
* Project assignment tracking
* Unique ID validation
* Better file format (CSV/JSON)
* Login and authentication system
* Project status management
* Freelancer rating system

## Author

Developed as a C++ Object-Oriented Programming project to demonstrate management of freelancers, clients, and projects using file handling and OOP principles.
