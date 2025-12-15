#!/bin/bash

# This is a shell script to compile the SocialNet C++ program.
# This version is tailored for Windows (using Git Bash or similar)
# and will create a .exe file.

echo "Attempting to compile main.cpp..."

# We use g++ (the standard C++ compiler)
# -std=c++14: Use C++14 standard to allow modern features (like auto in lambda)
# -Wall -Wextra: Enables all important compiler warnings (good practice).
# -o SocialNet.exe: Specifies the output executable file ('.exe' is standard for Windows).
# main.cpp: The source file to compile.
g++ -std=c++14 -Wall -Wextra main.cpp -o SocialNet.exe

# Check if the last command (g++) was successful
if [ $? -eq 0 ]; then
    echo "Compilation successful!"
    echo "You can now run your program by typing: ./SocialNet.exe"
else
    echo "Compilation failed. Please review the error messages above."
fi