# Student Attendance Management System

A C-based console application developed for the AIT101 Programming Language C Final Project at Xiamen University Malaysia.

This project aims to develop a computerized Student Attendance Management System to replace traditional paper-based attendance recording methods. The system allows Academic staff, Lecturers, and Students to manage attendance information efficiently through a role-based console interface.

The system supports attendance recording, data persistence, attendance analysis, report generation, and automated warning notifications using C programming concepts such as structures, functions, file handling, arrays, pointers, and modular programming.

---

## Project Objectives

Traditional manual attendance management may cause problems such as:

- Data loss from paper-based records
- Time-consuming attendance calculations
- Difficulty generating attendance reports
- Lack of effective monitoring for low attendance students

This system provides a digital solution to store, process, and analyze attendance data efficiently.

---

## System Modules

### 1. Academic Module (Administrator)

The Academic user has full control over the system.

Functions:

- Register new lecturers
- Register new subjects
- View attendance reports:
  - By subject
  - By lecturer
- Calculate student attendance percentage
- Issue attendance warnings for students below 80%
- View warning history

---

### 2. Lecturer Module

Lecturers manage attendance records for their assigned subjects.

Functions:

- Register students under subjects
- Create class rosters
- Record daily attendance:
  - Present (P)
  - Absent (A)
- Update attendance records
- View subject attendance lists

---

### 3. Student Module

Students can only access their own attendance information.

Functions:

- View attendance percentage by subject
- Check attendance records
- Receive warning notifications when attendance is below 80%

---

## Technical Implementation

### Programming Language

- C Programming Language

### Programming Concepts Applied

- Structures (`struct`)
- Functions
- Arrays
- Pointers
- Decision making (`if-else`, `switch-case`)
- Loops (`for`, `while`)
- Header files
- File input/output operations

---

## Data Storage Design

The system uses text files to store and retrieve data permanently.
