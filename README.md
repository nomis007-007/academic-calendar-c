# Academic Calendar Management System

This project is a C-based Academic Calendar Management System for teachers and students. It allows users to log in, view, add, and edit events, with all data stored in CSV files.

## Features

- **User Authentication:** Login system for teachers and students using credentials from `Users.csv`.
- **Role-Based Access:**
  - **Teachers:** View, add, and edit events.
  - **Students:** View events only.
- **Event Management:** Add, edit, and display events by month.
- **Persistent Storage:** Events and users are stored in `Events.csv` and `Users.csv`.
- **Sorting:** Events are sorted by date and time.

## File Structure

- `project.c` — Main source code.
- `Users.csv` — Stores user credentials (`username,password,role`).
- `Events.csv` — Stores event details (`date,time,title`).

## How to Compile and Run

1. Open a terminal in the project directory.
2. Compile the code:
   ```
   gcc project.c -o calendar
   ```
3. Run the program:
   ```
   calendar.exe
   ```

## CSV Format

- **Users.csv**
  ```
  Alice,Pass1234,student
  Bob,SecurePass,teacher
  ```
- **Events.csv**
  ```
  01-01-2025,10:30,Team Meeting
  02-01-2025,09:30,Code Review
  ```

## Usage

- Start the program and log in with your credentials.
- Teachers can view, add, and edit events.
- Students can only view events by month.
- All changes are saved to `Events.csv` when logging out.

## License

For educational use only.
