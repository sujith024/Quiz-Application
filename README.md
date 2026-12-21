# Simple C Quiz

The program asks five questions, counts correct answers and saves the score with a roll number.

## Run in VS Code

1. Open the project folder in VS Code.
2. Select **Terminal → New Terminal**.
3. Type `gcc main.c -o quiz` and press Enter.
4. Type `.\quiz.exe` and press Enter on Windows.

GCC must be installed. On Linux or macOS, use `./quiz` in step 4.

## Use the program

1. Choose 1 to take the quiz. Enter your roll number as one word, up to 20 characters.
2. Enter an uppercase A, B, C or D for each question.
3. Choose 2 and enter the same roll number to see saved scores.
4. Choose 3 to exit.

The program creates `results.txt` in the folder where it runs.

The simple `%s` input does not enforce the 20-character limit. A longer roll number can overflow the 21-character array. The same limit applies to roll numbers in `results.txt`.

## Read the code

Start at `main`. It prints the menu and uses `if` to choose an action.

The `questions` array stores question text. `answers` stores the matching letters. The first position is 0, so `questions[0]` goes with `answers[0]`.

There are three functions we wrote.

- `takeQuiz` uses a `for` loop to ask each question. It adds 1 to the score for a correct answer.
- `saveResult` adds a roll number and score to the file.
- `showResult` reads the file and prints scores with the same roll number.

Useful symbols

- `int` means a whole number. `char` holds a character.
- `%d`, `%c` and `%s` mean number, character and text in a format string.
- `&choice` tells `scanf` where to put the number.
- `==` checks whether two values are equal.
- `"a"` opens a file to add text. `"r"` opens it to read.
- `strcmp` returns 0 when two strings match.

Try changing one question and its answer in the two arrays. Compile and run again.

## Project files

- `main.c` contains all C code.
- The PDF is a report draft. Add your team details and contributions.
- `screenshots/` contains images reconstructed from program output. Replace them with your own captures if required.
- `tests/test_quiz.py` runs automated tests with Python 3 and GCC. Run it with `python tests/test_quiz.py`.
