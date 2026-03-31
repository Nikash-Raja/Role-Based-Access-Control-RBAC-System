# Role-Based Access Control System

A C++ console application demonstrating Object-Oriented Programming concepts through a user management system with role-based permissions.

## Overview

This system manages users with three distinct roles, each having different access levels. Data persists through file storage, maintaining records between program sessions.

## Roles & Permissions

| Role | Create | Read | Update | Delete |
|------|--------|------|--------|--------|
| **Admin** | ✅ | ✅ | ✅ | ✅ |
| **Member** | ❌ | ✅ | ✅* | ❌ |
| **Guest** | ❌ | ✅** | ❌ | ❌ |

*\*Members can only update their own profile*  
*\*\*Guests see limited information (name & role only)*

## OOP Concepts Demonstrated

- **Abstraction** - Abstract base class with pure virtual functions
- **Inheritance** - Admin, Member, Guest classes derived from Role
- **Polymorphism** - Virtual functions enable role-specific behavior at runtime
- **Encapsulation** - Private data members with public interfaces

## Features

- Full CRUD operations for Admin
- Member login verification
- Role-specific menus
- File-based storage (`users.txt`)
- Input validation
- Automatic sample data on first run

## File Structure
├── main.cpp # Main program source
├── users.txt # Data storage (auto-generated)
└── README.md # Documentation

## Installation & Usage

**Compile:**
```bash
g++ -std=c++17 main.cpp -o rbac_system
run:  ./rbac_system

