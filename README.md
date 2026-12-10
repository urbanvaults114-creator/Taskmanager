# Linked-List Task Manager (VS Code Project)
Student: Usman Ali | Roll No: 252031 | Project ID: P49 | Language: C++

## Folder Structure
```
TaskManager/
├── .vscode/              (VS Code settings: build, run, debug)
├── backend/
│   ├── include/TaskList.h
│   ├── src/TaskList.cpp  (linked list + file handling)
│   ├── src/main.cpp      (C++ server + API)
│   └── lib/httplib.h
├── frontend/
│   ├── index.html
│   ├── css/style.css
│   └── js/app.js
├── database/tasks.txt
└── README.md
```

## Zaroori cheezein
1. VS Code
2. C++ compiler (g++)  -> Windows par MSYS2 / MinGW-w64
3. VS Code extension: "C/C++" (Microsoft)

## Run karne ke steps
1. VS Code > File > Open Folder > `TaskManager` folder select karein.
2. Terminal > Run Task... > **Run Server**  (ya Ctrl+Shift+B)
3. Browser mein kholein: http://localhost:3000
4. Server band karne ke liye terminal mein Ctrl+C.

## Debug
F5 dabayein. Breakpoint `backend/src/TaskList.cpp` mein laga sakte hain.

## API
GET /api/tasks | GET /api/tasks/{id} | POST /api/tasks | DELETE /api/tasks/{id}
PUT /api/tasks/{id}/complete | POST /api/reverse | POST /api/save | POST /api/load
