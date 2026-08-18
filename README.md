<div align="center">

# SmartShop

### Desktop Business Management System · C++ · Qt · Oracle · Arduino

A desktop application for managing shops, transactions, tenants, employees, complaints and events through a Qt-based interface.

**End-of-Year Project — ESPRIT**

</div>

---

## Overview

**SmartShop** is a desktop business management application developed with **C++ and Qt**.

The application centralizes several administrative and commercial operations within one interface, including shop management, transactions, employees, tenants, complaints and events.

The project also integrates external services and hardware features such as:

- Arduino serial communication;
- SMS functionality;
- email and API communication;
- statistics and charts;
- PDF generation;
- data export.

---

## Main Features

### Shop Management

Manage shop-related information through CRUD operations:

- create shops;
- view existing records;
- update information;
- delete records;
- search and filter data.

---

### Transaction Management

The transaction module provides tools for:

- recording transactions;
- updating transaction information;
- removing transactions;
- searching records;
- displaying transaction-related statistics.

---

### Tenant Management

SmartShop includes a dedicated module for managing tenant information.

Users can:

- add tenants;
- update records;
- delete tenants;
- search and sort stored information.

---

### Employee Management

The employee module provides:

- employee creation;
- employee information updates;
- record deletion;
- search and filtering;
- administrative management.

---

### Complaints

The application includes complaint management for tracking and organizing submitted issues.

The module supports:

- complaint creation;
- history tracking;
- updates;
- filtering and search.

---

### Events

SmartShop includes event-management functionality with calendar-related features.

Events can be managed from the desktop interface alongside the other business modules.

---

## Statistics

The application uses **Qt Charts** to provide visual representations of business data.

Statistics can be used to summarize information from the different management modules.

```text
Database
   │
   ▼
Application Data
   │
   ▼
Aggregation
   │
   ▼
Qt Charts
   │
   ▼
Statistics Dashboard
```

---

## Reports & Export

SmartShop includes reporting and export functionality.

Depending on the module, data can be exported or presented through:

- PDF reports;
- CSV files;
- spreadsheet-compatible exports;
- printable documents.

Qt PrintSupport is used for document and printing-related functionality.

---

## Arduino Integration

The project communicates with an **Arduino board through a serial connection**.

```text
SmartShop Desktop App
        │
        │ Serial Communication
        ▼
     Arduino
        │
        ▼
 Hardware Interaction
```

The application uses Qt's:

```text
Qt SerialPort
```

module to communicate with the connected board.

Serial configuration must match the Arduino firmware, including:

- COM port;
- baud rate;
- communication protocol.

---

## External Communication

The repository contains modules related to:

### SMS

```text
smsmanager.*
advancedsmsmanager.*
```

These components handle SMS-related functionality.

### Email

```text
email.*
```

Used for email-related communication.

### API Communication

```text
apihandler.*
```

Used for external network/API requests.

---

## Architecture

The application follows a desktop modular architecture.

```text
                   ┌──────────────────┐
                   │      Login       │
                   └────────┬─────────┘
                            │
                            ▼
                   ┌──────────────────┐
                   │   Main Window    │
                   │       Qt         │
                   └────────┬─────────┘
                            │
         ┌──────────────────┼────────────────────┐
         │                  │                    │
         ▼                  ▼                    ▼
   Business Modules     Communication        Hardware
         │                  │                    │
         │                  ├── SMS              └── Arduino
         │                  ├── Email
         │                  └── API
         │
         ├── Shops
         ├── Transactions
         ├── Tenants
         ├── Employees
         ├── Complaints
         └── Events
                │
                ▼
          Qt SQL / QODBC
                │
                ▼
          Oracle Database
```

---

## Tech Stack

### Application

<p>
  <img src="https://cdn.jsdelivr.net/gh/devicons/devicon@latest/icons/cplusplus/cplusplus-original.svg" width="44" height="44" alt="C++" />
  &nbsp;&nbsp;
  <img src="https://cdn.jsdelivr.net/gh/devicons/devicon@latest/icons/qt/qt-original.svg" width="44" height="44" alt="Qt" />
  &nbsp;&nbsp;
  <img src="https://cdn.jsdelivr.net/gh/devicons/devicon@latest/icons/oracle/oracle-original.svg" width="44" height="44" alt="Oracle" />
  &nbsp;&nbsp;
  <img src="https://cdn.jsdelivr.net/gh/devicons/devicon@latest/icons/arduino/arduino-original.svg" width="44" height="44" alt="Arduino" />
</p>

- C++17
- Qt 6
- Qt Widgets
- Qt SQL
- Qt Network
- Qt SerialPort
- Qt Charts
- Qt PrintSupport
- Qt Multimedia
- Qt Core5Compat
- qmake

### Database

- Oracle Database XE
- QODBC

### Hardware

- Arduino
- Serial communication

---

## Project Structure

```text
.
├── main.cpp
├── mainwindow.cpp
├── mainwindow.h
├── mainwindow.ui
│
├── login.cpp
├── login.h
├── login.ui
│
├── connection.cpp
├── connection.h
│
├── boutique.cpp
├── boutique.h
│
├── transaction.cpp
├── transaction.h
│
├── locataires.cpp
├── locataires.h
│
├── employer.cpp
├── employer.h
│
├── reclamation.cpp
├── reclamation.h
│
├── evenement.cpp
├── evenement.h
│
├── arduino.cpp
├── arduino.h
│
├── smsmanager.cpp
├── smsmanager.h
│
├── advancedsmsmanager.cpp
├── advancedsmsmanager.h
│
├── email.cpp
├── email.h
│
├── apihandler.cpp
├── apihandler.h
│
├── src/
├── src.qrc
│
├── SmartShop.sql
├── sans_titre.pro
└── README.md
```

---

## Main Components

| Component | Purpose |
|---|---|
| `mainwindow.*` | Main interface and module navigation |
| `login.*` | Authentication interface |
| `connection.*` | Database connection |
| `boutique.*` | Shop management |
| `transaction.*` | Transactions and statistics |
| `locataires.*` | Tenant management |
| `employer.*` | Employee management |
| `reclamation.*` | Complaint management |
| `evenement.*` | Event management |
| `arduino.*` | Arduino communication |
| `smsmanager.*` | SMS functionality |
| `email.*` | Email functionality |
| `apihandler.*` | External API communication |

---

## Database Configuration

SmartShop connects to Oracle using Qt's:

```cpp
QSqlDatabase::addDatabase("QODBC");
```

The database configuration is loaded from:

```text
config.ini
```

The default Oracle connection targets:

```text
localhost:1521/XE
```

Create a local `config.ini` with your own credentials.

Example:

```ini
[Database]
name=Driver={Oracle in XE};Dbq=//localhost:1521/XE;
username=your_username
password=your_password
```

Do not commit real database credentials.

---

## Requirements

Before running the project, install:

- Windows 10 or later;
- Qt 6;
- Qt Creator;
- a compatible MinGW kit;
- Oracle Database XE;
- Oracle ODBC driver.

Optional features require:

- Arduino board and serial driver;
- SMS service configuration;
- email configuration;
- external API credentials.

---

## Getting Started

### 1. Clone the repository

After renaming:

```bash
git clone https://github.com/ihebjdey2/smartshop-desktop.git
cd smartshop-desktop
```

---

### 2. Open the Qt project

Open:

```text
sans_titre.pro
```

using **Qt Creator**.

---

### 3. Configure Qt

Select a Qt 6 kit containing the required modules.

The project uses:

```text
Widgets
SQL
Network
Multimedia
PrintSupport
Charts
SerialPort
Core5Compat
```

---

### 4. Configure Oracle

Install and start Oracle Database XE.

Configure the Oracle ODBC driver and create your local:

```text
config.ini
```

with the database connection information.

The application already reads the database name, username and password from this configuration file instead of requiring them directly in the source code.

---

### 5. Build

From Qt Creator:

```text
Build → Build Project
```

Or using qmake:

```bash
qmake sans_titre.pro
make
```

---

### 6. Run

Launch the application from Qt Creator after successfully connecting to the database.

---

## Arduino Setup

To use the hardware features:

1. Connect the Arduino board.
2. Install the appropriate serial driver.
3. Check the assigned COM port.
4. Make sure the Arduino firmware uses the protocol expected by the Qt application.
5. Start SmartShop and establish the serial connection.

---

## Engineering Concepts

This project covers:

- C++ desktop development;
- Qt application development;
- object-oriented programming;
- relational database integration;
- SQL and ODBC;
- CRUD operations;
- desktop UI design;
- hardware/software communication;
- serial communication;
- API integration;
- data visualization;
- report generation;
- event-driven programming.

---

## Academic Context

SmartShop was developed as an **End-of-Year Project at ESPRIT**.

The project combines desktop software development, database management and embedded-system integration through Qt, C++, Oracle and Arduino.

---

## Project Status

SmartShop is an academic desktop application demonstrating the integration of business-management software with relational databases, external communication services and Arduino hardware.

---

## Author

**Iheb Jdey**

Software Engineer · Full-Stack · Mobile · Applied AI

[Portfolio](https://ihebjdey.tn) ·
[LinkedIn](https://www.linkedin.com/in/jdey-iheb) ·
[GitHub](https://github.com/ihebjdey2)
