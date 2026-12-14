TYPESPRINT - C HACKATHON PROJECT
================================

FILES
- main.c        Main C program
- sentences.txt Random sentences used in the test
- README.txt    These instructions

RUN ON WINDOWS (GCC / MinGW)
1. Keep main.c and sentences.txt in the same folder.
2. Open Command Prompt or VS Code terminal in this folder.
3. Compile:
      gcc main.c -o typesprint
4. Run:
      .\typesprint.exe

RUN ON LINUX
1. Open a terminal in this folder.
2. Compile:
      gcc main.c -o typesprint
3. Run:
      ./typesprint

FEATURES
- Random sentence selection from sentences.txt
- Measures elapsed wall-clock time
- Calculates WPM and character accuracy
- Prints incorrect typed characters in ANSI red
- Saves each student's best WPM in best.txt
- Saves attempts in history.txt and prints the latest 10

NOTES
- The program creates best.txt and history.txt automatically when run.
- Spaces in names are changed to underscores in the saved text files.
- The terminal should support ANSI escape colours for red error highlighting.
- For a fair WPM score, type the full sentence and press ENTER.
