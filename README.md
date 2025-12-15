# COL106 Long Assignment — SocialNet Simulator
**Author:** Avaneesh R   
**Entry Number:** 2024MT60222 
**Course:** COL106 — Data Structures & Algorithms <br>
**Long Assignment 2**

---

## Overview

This program simulates a miniature **social networking platform** built entirely using C++ data structures and custom-designed classes.  
It demonstrates the deep usage of data structures, including **AVL Trees**, **Graphs**, and **Hash Maps**, as well as robust command-line parsing and error handling.

---

## Features Implemented

| Feature | Description |
|----------|-------------|
| `ADD USER` | Adds one or multiple users at once. Usernames are case-insensitive. |
| `ADD FRIEND` | Connects two existing users bidirectionally (friendship edge). Handles duplicates & invalid users. |
| `ADD POST` | Adds a timestamped post for a user, stored internally in an AVL tree. Rejects empty posts. |
| `OUTPUT POSTS` | Prints all or the most recent *N* posts by a user. Gracefully handles invalid or missing inputs. |
| `LIST FRIENDS` | Displays a sorted list of a user’s friends. Handles users with no friends. |
| `DOS` | Computes **Degrees of Separation** between two users using BFS. Detects disconnected users. |
| `SUGGEST FRIENDS` | Suggests users at distance 2 (friends-of-friends), ranked by mutual friends. |
| `EXIT` | Gracefully terminates the program. |
| `HELP` | Displays the syntaxes and descriptions of the functions that can be used by the user. |
---

## Additional Highlights

- **Multiple User Creation at Once:**  
  You can create multiple users in one command:  
  ```
  add user lakshay arjun riya manav kavya
  ```
  → All users are added in a single go.

- **Case-Insensitive Usernames:**  
  All usernames are normalized internally to lowercase, ensuring commands work seamlessly regardless of input case.

- **Comprehensive Error Handling:**  
  - Detects missing, invalid, or duplicate inputs in every command.  
  - Prevents crashes on empty or non-numeric parameters.  
  - Rejects self-friendships and duplicate friendships.  
  - Gracefully handles users with no posts or friends.  
  - Gives descriptive and consistent error messages.  

- **Chronologically Ordered Posts (Using AVL Trees):**  
  Posts are stored in a self-balancing AVL tree, timestamped at creation, ensuring O(log n) insertion and retrieval.

- **Friend Suggestion Logic:**  
  Suggests users with **degree of separation = 2**, sorted by mutual friend count (descending) and name (ascending).

- **Memory-Safe and Modular Design:**  
  Each dynamically created object (users, posts) is properly released via destructors.

---

## Data Structures Used

| Data Structure | Usage |
|----------------|--------|
| `unordered_map` | Stores users efficiently by username key |
| `vector` | Stores friends list and in-order traversal of AVL tree |
| `queue` | Used for BFS in degrees-of-separation computation |
| `AVL Tree` | Stores posts in insertion order with timestamps |
| `time_t` | For storing and formatting post timestamps |

---

## Design Strengths

- **O(log n)** operations for post insertions and lookups.  
- **O(V + E)** time BFS for degrees of separation.  
- **Stable, human-readable CLI interface.**  
- **Zero crashes or undefined behavior under invalid input.**  
- **Easily extensible:** can add “delete user” or “mutual posts” features later.

---

# How to Compile and Run (Git Bash on Windows)

These instructions will guide you through compiling and running your C++ SocialNet project using Git Bash.

**Prerequisites:**
* You must have `g++` (a C++ compiler) installed and accessible from Git Bash. (This is included with MinGW-w66, which comes with Git for Windows).
* Both `main.cpp` and `compile.sh` must be in the same folder.

---

### Step 1: Open Git Bash in Your Project Folder

Navigate to the folder containing your `main.cpp` and `compile.sh` files. Right-click anywhere in the empty white space of the folder and select **"Git Bash Here"**.



### Step 2: Make the Script Executable (One-Time Setup)

Before you can run the script, you need to give it permission to execute. You only need to do this **one time**.

In the Git Bash terminal that appears, type the following command and press **Enter**:

```bash
chmod +x compile.sh
```
And then type the following in the next line:
```bash
./compile.sh
```
Then just run the program file by typing:
```bash
./SocialNet.exe
```
And the program should start now.

---

# How to Compile and Run (Linux & macOS)

These instructions will guide you through compiling and running your C++ SocialNet project on a Linux or macOS terminal.

**Prerequisites:**
* You must have `g++` (a C++ compiler) installed.
    * On **macOS**, you can get this by installing Xcode Command Line Tools (run `xcode-select --install` in your terminal).
    * On **Linux** (like Ubuntu/Debian), you can get this by running `sudo apt update && sudo apt install build-essential`.
* Both `main.cpp` and `compile.sh` must be in the same folder.

---

### Step 1: Open Your Terminal

Open your `Terminal` application. Navigate to your project folder using the `cd` (change directory) command.

*Example:*
```bash
cd ~/Desktop/MyProjectFolder
```
And then just type the following three lines one by one on the terminal to run the program:
```bash
chmod +x compile.sh
./compile.sh
./SocialNet.exe
```